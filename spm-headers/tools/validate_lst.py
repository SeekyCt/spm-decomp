"""
Simple tool to check rel addresses aren't listed as absolute
"""

from argparse import ArgumentParser
from collections import defaultdict
from collections.abc import Iterable, Sequence
from contextlib import nullcontext
from dataclasses import dataclass
from itertools import chain
from pathlib import Path
from sys import exit, stdout
from typing import Literal, NotRequired, TypeAlias, TypedDict, cast

import yaml

try:
    from yaml import CLoader as Loader
except ImportError:
    from yaml import Loader


Symbol: TypeAlias = "DolSymbol | RelSymbol"
Location: TypeAlias = int | tuple[int, int, int]


class DolSymbol:
    """Container for a symbol in a dol file"""

    addr: int
    name: str

    text: str
    comma_parts: list[str]
    pre_comments: Sequence[str]

    def __init__(self, name: str, comma_parts: list[str], text_raw: str, pre_comments: list[str]):
        self.addr = int(comma_parts[0], 16)
        self.name = name

        self.text = text_raw
        self.comma_parts = comma_parts
        self.pre_comments = pre_comments

    def __lt__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return self.addr < other.addr
        elif isinstance(other, RelSymbol):
            return self.addr <= 0x817f_ffff
        else:
            return NotImplemented

    def __eq__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return (self.addr, self.name) == (other.addr, other.name)
        else:
            return False

    def __repr__(self) -> str:
        return f"{self.addr:x}"
    
    def get_location(self) -> Location:
        return self.addr


class RelSymbol:
    """Container for a symbol in a rel file"""

    module_id: int
    section_id: int
    offset: int
    name: str

    text: str
    comma_parts: list[str]
    pre_comments: Sequence[str]

    def __init__(self, name: str, comma_parts: list[str], text_raw: str, pre_comments: list[str]):
        module_id, section_id, offset = comma_parts
        self.module_id = int(module_id, 0)
        self.section_id = int(section_id, 0)
        self.offset = int(offset, 16)
        self.name = name

        self.text = text_raw
        self.comma_parts = comma_parts
        self.pre_comments = pre_comments

    def _tuple(self) -> tuple[int, int, int]:
        return (self.module_id, self.section_id, self.offset)

    def __lt__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return other.addr > 0x817f_ffff
        elif isinstance(other, RelSymbol):
            return self._tuple() < other._tuple()
        else:
            return NotImplemented

    def __eq__(self, other: object) -> bool:
        if isinstance(other, DolSymbol):
            return (self._tuple(), self.name) == (self._tuple(), other.name)
        else:
            return False

    def __str__(self) -> str:
        return f"{self.module_id},{self.section_id},{self.offset:x}"
    
    def get_location(self) -> Location:
        return self._tuple()


def load_lst(filename: str) -> tuple[list[Symbol], list[str]]:
    """Parses an LST symbol map"""

    # Load LST
    with open(filename) as f:
        lines = f.readlines()

    # Parse lines
    symbols: list[Symbol] = []
    comments: list[str] = []
    for i, line in enumerate(lines):
        line_raw = line.rstrip("\r\n")

        # Ignore comments and whitespace
        line = line.strip()
        if line.startswith("/") or len(line) == 0:
            comments.append(line_raw)
            continue

        # Try parse
        try:
            # Dol - addr:name
            # Rel - moduleId,sectionId,offset:name
            colon_parts = [s.strip() for s in line.split(":")]
            other, name = colon_parts
            comma_parts = [s.strip() for s in other.split(',')]
            if len(comma_parts) == 1:
                symbols.append(
                    DolSymbol(
                        name,
                        comma_parts,
                        line_raw,
                        comments
                    )
                )
                comments = []
            else:
                symbols.append(
                    RelSymbol(
                        name,
                        comma_parts,
                        line_raw,
                        comments
                    )
                )
                comments = []
        except Exception as e:  # noqa: BLE001
            raise Exception(f"Error on line {i+1}: {e}")  # noqa: TRY002

    return symbols, comments

@dataclass
class SymbolGroup:
    symbols: list[Symbol]

@dataclass
class CommentGroup:
    comments: list[str]


def load_lst_grouped(filename: str) -> list[SymbolGroup | CommentGroup]:
    """Parses an LST symbol map, split by comments"""

    # Load LST
    with open(filename) as f:
        lines = f.readlines()

    # Parse lines
    symbols: list[SymbolGroup | CommentGroup] = []
    for i, line in enumerate(lines):
        line_raw = line.rstrip("\r\n")

        line = line.strip()
        if line.startswith("/") or len(line) == 0:
            if len(symbols) == 0 or isinstance(symbols[-1], SymbolGroup):
                symbols.append(CommentGroup([]))
            cast(CommentGroup, symbols[-1]).comments.append(line_raw)
            continue

        # Try parse
        try:
            if len(symbols) == 0 or isinstance(symbols[-1], CommentGroup):
                symbols.append(SymbolGroup([]))

            # Dol - addr:name
            # Rel - moduleId,sectionId,offset:name
            colon_parts = [s.strip() for s in line.split(":")]
            other, name = colon_parts
            comma_parts = [s.strip() for s in other.split(',')]
            if len(comma_parts) == 1:
                cast(SymbolGroup, symbols[-1]).symbols.append(
                    DolSymbol(
                        name,
                        comma_parts,
                        line_raw,
                        []
                    )
                )
            else:
                cast(SymbolGroup, symbols[-1]).symbols.append(
                    RelSymbol(
                        name,
                        comma_parts,
                        line_raw,
                        []
                    )
                )
        except Exception as e:  # noqa: BLE001
            raise Exception(f"Error on line {i+1}: {e}")  # noqa: TRY002

    return symbols


class RelSectionDesc(TypedDict):
    offset: int
    length: int
    executable: NotRequired[bool]
    address: NotRequired[int]


class RelModuleDesc(TypedDict):
    name: str
    module_id: int
    sections: list[RelSectionDesc]
    base_address: NotRequired[int]
    bss_address: NotRequired[int]


@dataclass
class SectionInfo:
    modules: dict[int, RelModuleDesc]

    def find(self, symbol: Symbol) -> RelSectionDesc | None:
        match symbol:
            case DolSymbol(addr=addr):
                if 0 not in self.modules:
                    return None

                for section in self.modules[0]["sections"]:
                    assert "address" in section
                    if section["address"] <= addr < section["address"] + section["length"]:
                        return section

                return None

            case RelSymbol(module_id=module_id, section_id=section_id):
                module = self.modules.get(module_id)
                if module is None:
                    return None
                if section_id > len(module["sections"]):
                    return None
                return module["sections"][section_id]

    def all_sections(self) -> Iterable[RelSectionDesc]:
        return chain(*(module["sections"] for module in self.modules.values()))

    @staticmethod
    def load(path: Path | None) -> "SectionInfo | None":
        if path is None:
            return None

        with path.open() as f:
            dat = yaml.load(f, Loader)

            for i in range(len(dat)):
                dat[i]["sections"] = [RelSectionDesc(**section) for section in dat[i]["sections"]]

            modules = {module["module_id"] : module for module in dat}
            assert len(modules) == len(dat), "Duplicated module ids"

            return SectionInfo(modules)


def check_absolute_rel_syms(symbols: Iterable[Symbol]) -> bool:
    rel_errors: list[DolSymbol] = []
    for sym in symbols:
        if isinstance(sym, DolSymbol) and 0x80c0_0000 < sym.addr < 0x817f_ffff:
            rel_errors.append(sym)

    for sym in rel_errors:
        print(
            f"Absolute address used for rel symbol {sym.name} ({sym.addr:x})"
        )

    return len(rel_errors) > 0


def check_order_errors(symbols: Sequence[Symbol], sections: SectionInfo | None) -> bool:
    if len(symbols) == 0:
        return False

    section_positions: defaultdict[int, Symbol | None] = defaultdict(lambda: None)

    order_errors: list[tuple[Symbol, Symbol]] = []
    for sym in symbols:
        section_key: int
        if sections is not None:
            section = sections.find(sym)
            assert section is not None, f"Can't find {sym}"
            section_key = id(section)
        else:
            section_key = id(0)
        last = section_positions[section_key]

        if last is not None and sym < last:
            order_errors.append((last, sym))
            continue
        section_positions[section_key] = sym

    for (last, sym) in order_errors:
        print(f"Unsorted symbols {last} {sym}")

    return len(order_errors) > 0


def check_hex_casing(symbols: list[Symbol]) -> bool:
    fail = False
    for symbol in symbols:
        if not all(p.isnumeric() or p.islower() for p in symbol.comma_parts):
            print(f"Uppercase hex found in {symbol.name}")
            fail = True

    return fail


def check_trailing_whitespace(symbols: list[Symbol], post_comments: list[str]) -> bool:
    def any_trailing(l: Sequence[str]):
        return any(len(s) > 0 and s[-1].isspace() for s in l)

    fail = False
    for symbol in symbols:
        if any_trailing((symbol.text, *symbol.pre_comments)):
            print(f"Found trailing whitespace near {symbol.name}")

    if any_trailing(post_comments):
        print("Found trailing whitespace near end of file")

    return fail


def check_duplicate_symbols(symbols: list[Symbol]) -> bool:
    fail = False
    names: set[str] = set()
    for symbol in symbols:
        if symbol.name in names:
            print(f"Multiple definitions of name {symbol.name}")
            fail = True
        names.add(symbol.name)

    locations: set[Location] = set()
    for symbol in symbols:
        location = symbol.get_location()
        if location in locations:
            print(f"Multiple definitions at {symbol}")
            fail = True
        locations.add(location)

    return fail


def main_check(path: str, section_info: Path):
    fail = False

    sections = SectionInfo.load(section_info)

    symbols, post_comments = load_lst(path)

    fail = check_absolute_rel_syms(symbols) or fail

    fail = check_order_errors(symbols, sections) or fail

    fail = check_hex_casing(symbols) or fail

    fail = check_trailing_whitespace(symbols, post_comments) or fail

    fail = check_duplicate_symbols(symbols) or fail

    if fail:
        print("Invalid lst", path)
        exit(1)


def strip_join_lines(text: Sequence[str]) -> str:
    return '\n'.join(line.rstrip() for line in text)


def clean_symbol_text(symbol: Symbol) -> str:
    match symbol:
        case DolSymbol(addr=addr, name=name):
            return f"{addr:x}:{name}"
        case RelSymbol(module_id=module_id, section_id=section_id, offset=offset, name=name):
            return f"{module_id},{section_id},{offset:x}:{name}"


def remove_identical(symbols: list[Symbol], post_comments: list[str]) -> tuple[list[Symbol], list[str]]:
    if len(symbols) == 0:
        return symbols, post_comments

    prev = symbols[0]
    ret: list[Symbol] = [prev]
    popped_comments: list[str] = []
    for symbol in symbols[1:]:
        popped_comments.extend(symbol.pre_comments)
        if prev != symbol:
            symbol.pre_comments = popped_comments
            popped_comments = []
            ret.append(symbol)

        prev = symbol

    return ret, post_comments


def main_format(path: str, in_place: bool, strip_comments: bool):
    symbols, post_comments = load_lst(path)
    symbols.sort()
    symbols, post_comments = remove_identical(symbols, post_comments)

    with (
        Path(path).open('w') if in_place
        else nullcontext(stdout)
    ) as out:
        for symbol in symbols:
            if not strip_comments and symbol.pre_comments:
                print(strip_join_lines(symbol.pre_comments), file=out)
            print(clean_symbol_text(symbol), file=out)
        if not strip_comments and post_comments:
            print(strip_join_lines(post_comments), file=out)


def remove_identical_alt(symbols: list[SymbolGroup | CommentGroup]):
    known: set[tuple[Location, str]] = set()
    for group in symbols:
        match group:
            case SymbolGroup(symbol_group):
                new_group: list[Symbol] = []
                for symbol in symbol_group:
                    tag = (symbol.get_location(), symbol.name)
                    if tag not in known:
                        new_group.append(symbol)
                        known.add(tag)
                group.symbols = new_group

            case CommentGroup():
                pass


def main_grouped_format(path: str, in_place: bool):
    symbols = load_lst_grouped(path)
    remove_identical_alt(symbols)

    with (
        Path(path).open('w') if in_place
        else nullcontext(stdout)
    ) as out:
        for group in symbols:
            match group:
                case SymbolGroup(symbol_group):
                    for symbol in sorted(symbol_group):
                        print(clean_symbol_text(symbol), file=out)
                case CommentGroup(comment_group):
                    print(strip_join_lines(comment_group), file=out)


if __name__ == "__main__":
    parser = ArgumentParser()

    Command = Literal['check', 'format', 'grouped-format']
    subparsers = parser.add_subparsers(dest="command", required=True)

    sp_check = subparsers.add_parser('check')
    sp_check.add_argument('path')
    sp_check.add_argument('--by-sections', type=Path)

    sp_format = subparsers.add_parser('format')
    sp_format.add_argument('path')
    sp_format.add_argument('-i', '--in-place', action='store_true')
    sp_format.add_argument('-c', '--strip-comments', action='store_true')

    sp_grouped_format = subparsers.add_parser('grouped-format')
    sp_grouped_format.add_argument('path')
    sp_grouped_format.add_argument('-i', '--in-place', action='store_true')

    args = parser.parse_args()

    match cast(Command, args.command):
        case 'check':
            main_check(args.path, args.by_sections)
        case 'format':
            main_format(args.path, args.in_place, args.strip_comments)
        case 'grouped-format':
            main_grouped_format(args.path, args.in_place)
