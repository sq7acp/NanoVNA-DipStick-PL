#!/usr/bin/env python3
"""DipStick Lite fonts: a subset of the H4's fonts (vna_modules/dt_fonts.c).

Lite only uses the small (bold), big and huge fonts, and not every character of them.
This reads the bitmaps tools/dtfont.py made for the H4, keeps:
  smallb every printable ASCII character (USB "msg" can show any text)
  big    the characters Lite's text uses (found in its source strings)
  huge   as it is (digits, '.', '-', H, I)
plus any of the extra glyphs (Ohm, middle dot, minus, degree, en dash) Lite's
text uses, and writes vna_modules/dtl_fonts.c / dtl_fonts.h with 7-byte
character entries (the H4's are padded to 8). The bitmaps are copied
unchanged, so the text looks exactly the same.

    python3 tools/dtlfont.py          # from the repository root

Fails if a character Lite's text uses isn't in a font it is drawn with.
"""
import re
import sys

SRC = 'vna_modules/dt_fonts.c'
OUT_C, OUT_H = 'vna_modules/dtl_fonts.c', 'vna_modules/dtl_fonts.h'
# Lite's text: the screens, and the band names they show
TEXT_SOURCES = ['vna_modules/dtl_ui.c', 'vna_modules/dt_analyzer.c', 'vna_modules/dtl_pl.c', 'vna_modules/dtl_calc.h']
# What printf'd numbers and units can add
NUMBERS = set('0123456789.-+% ')
FONTS = ['dt_font_smallb', 'dt_font_big', 'dt_font_huge', 'dt_font_logo']
PL = {c: chr(0x85 + i) for i, c in enumerate('ĄĆĘŁŃÓŚŹŻąćęłńóśźż')}   # polskie litery: miejsca w czcionce (l_pl_slot)


def read_fonts(text):
    fonts = {}
    for name in FONTS:
        g = re.search(r'static const dt_glyph_t %s_g\[\] = \{(.*?)\};' % name, text, re.S).group(1)
        glyphs = [tuple(int(x) for x in m) for m in re.findall(
            r'\{\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\}', g)]
        b = re.search(r'static const uint8_t %s_b\[\d+\] = \{(.*?)\};' % name, text, re.S).group(1)
        bits = bytes(int(x, 16) for x in re.findall(r'0x([0-9a-f]{2})', b))
        m = re.search(r'const dt_font_t %s = \{%s_g, %s_b, 0x(\w+), 0x(\w+), (\d+), (\d+), (\d)\};' % (name, name, name), text)
        first, last, height, ascent, rle = int(m.group(1), 16), int(m.group(2), 16), int(m.group(3)), int(m.group(4)), int(m.group(5))
        assert len(glyphs) == last - first + 1, name
        fonts[name] = dict(glyphs=glyphs, bits=bits, first=first, last=last, height=height, ascent=ascent, rle=rle)
    return fonts


def glyph_bytes(font, i):
    """The bitmap bytes of glyph i (raw: (w*h+1)//2 bytes; RLE: runs until w*h pixels)."""
    off, w, h = font['glyphs'][i][:3]
    if not w:
        return b''
    if not font['rle']:
        return font['bits'][off:off + (w * h + 1) // 2]
    n, j = 0, off
    while n < w * h:
        n += (font['bits'][j] & 15) + 1
        j += 1
    return font['bits'][off:j]


# The tokens of C that matter here: comments (skipped), character constants and
# string literals (both kept: the keypad draws '<' from a char array). A quote
# inside a /* */ comment (like the 2.8" in dtl_ui.c's header) or inside a
# character constant ('"') must not pair up with a real string's quote: that
# shifts every literal after it.
C_TOKEN = re.compile(r'//[^\n]*|/\*.*?\*/|\'((?:[^\'\\\n]|\\.)*)\'|"((?:[^"\\\n]|\\.)*)"', re.S)


def source_text(src):
    """The text of every string literal and character constant in C source src."""
    return [m.group(1) if m.group(1) is not None else m.group(2)
            for m in C_TOKEN.finditer(src) if m.group(1) is not None or m.group(2) is not None]


def used_chars():
    chars = set(NUMBERS)
    for path in TEXT_SOURCES:
        for lit in source_text(open(path, encoding='utf-8').read()):
            chars |= set(PL.get(c, c) for c in unescape(lit) if ord(c) >= 0x20)
    return chars


ESCAPES = {'n': 10, 't': 9, 'r': 13, 'a': 7, 'b': 8, 'f': 12, 'v': 11}


def unescape(lit):
    """The characters a C literal's text stands for (\\xNN and octal escapes included)."""
    def one(m):
        e = m.group(1)
        if e[0] == 'x':
            return chr(int(e[1:], 16))
        if e[0] in '01234567':
            return chr(int(e, 8))
        return chr(ESCAPES[e]) if e in ESCAPES else e
    return re.sub(r'\\(x[0-9a-fA-F]{2}|[0-7]{1,3}|.)', one, lit, flags=re.S)


def big_chars():
    """DipStick PL: the characters drawn with the big font (to save flash): every literal on a line
    that draws at size 2 to 4 or fills the text buffer b, and the tables shown in big letters.
    The simulator stops on any character this misses (L_MISSING)."""
    keep = set(NUMBERS) | set('uHnpFm>') | {chr(0x7f)}
    def add(line):
        for lit in source_text(line):
            keep.update(PL.get(c, c) for c in unescape(lit) if ord(c) >= 0x20)
    for path in TEXT_SOURCES:
        src = open(path, encoding='utf-8').read()
        for line in src.split('\n'):
            if re.search(r'l_(text|textf|lines)\(.*, [234], C_|l_text\(.*, [234], (on|c|fg)\b|strcpy\(b|plot_printf\(b|"dt_bands|const char \*u = |looks', line) or 'l_kp_keys[' in line:
                add(line)
        for name in ('dt_bands[', 'dt_custom_band', 'l_menu[LM_COUNT]', 'l_cal_ranges[]', 'l_cal_part[3]', 'l_coax[]'):
            i = src.find(name + '')
            while i >= 0:
                j = src.find('};', i)
                eq = src.find('{', i)
                if 0 <= eq < j and src[i:eq].count('\n') < 2 and ';' not in src[i:eq]: add(src[i:j])
                i = src.find(name, i + 1)
        if path.endswith('dtl_calc.h'):
            for m in re.finditer(r'^  \{"([^"]*)"', src, re.M): keep.update(PL.get(c, c) for c in m.group(1))
        if 'Smith' in src:
            keep.update('Wykres Smitha')
    keep.update('antenie radiu') ; keep.update(PL.get(c, c) for c in 'Własny')
    return keep


def subset(font, keep):
    """Copy of font with only the characters in keep, range trimmed to them."""
    codes = [font['first'] + i for i, g in enumerate(font['glyphs']) if chr(font['first'] + i) in keep and (g[1] or g[5])]
    first, last = min(codes), max(codes)
    glyphs, bits = [], bytearray()
    for code in range(first, last + 1):
        i = code - font['first']
        g = font['glyphs'][i]
        if chr(code) not in keep:
            glyphs.append((0, 0, 0, 0, 0, 0))
            continue
        data = glyph_bytes(font, i)
        glyphs.append((len(bits) if g[1] else 0,) + g[1:])
        bits += data
    return dict(font, glyphs=glyphs, bits=bytes(bits), first=first, last=last)


def main():
    fonts = read_fonts(open(SRC, encoding='utf-8').read())
    used = used_chars()
    extras = set(chr(c) for c in range(0x7f, 0x97)) & used
    ascii_ = set(chr(c) for c in range(0x20, 0x7f))
    keep = {'dt_font_smallb': ascii_ | extras, 'dt_font_big': big_chars() & ((used & ascii_) | extras),
            'dt_font_huge': set(chr(c) for c in range(0x20, 0x80)), 'dt_font_logo': set('SQ7ACP')}
    out = {n: subset(fonts[n], keep[n]) for n in FONTS}

    # Every character Lite's text uses must be in the small and big fonts
    fails = 0
    for n in ('dt_font_smallb', 'dt_font_big'):
        f = out[n]
        for c in sorted(used if n == 'dt_font_smallb' else big_chars()):
            i = ord(c) - f['first']
            if not (0 <= i < len(f['glyphs'])) or not (f['glyphs'][i][1] or f['glyphs'][i][5]):
                print(f'{n}: missing {c!r} (0x{ord(c):02x})', file=sys.stderr)
                fails += 1
    if fails:
        sys.exit(1)

    h = ['// Generated by tools/dtlfont.py from vna_modules/dt_fonts.c, do not edit.',
         '// DipStick Lite\'s fonts: the H4\'s small bold, big, huge and the logo, only the characters',
         '// Lite uses. Licence notes: see dt_fonts.h.',
         '#pragma once', '#include <stdint.h>', '',
         '// 7 bytes a character (packed: the H4\'s dt_glyph_t is padded to 8)',
         'typedef struct __attribute__((packed)) { uint16_t off; uint8_t w, h; int8_t xo, yo; uint8_t adv; } dt_glyph_t;',
         'typedef struct { const dt_glyph_t *g; const uint8_t *bits; uint8_t first, last, height, ascent, rle; } dt_font_t;', '']
    c = ['// Generated by tools/dtlfont.py from vna_modules/dt_fonts.c, do not edit.',
         '#include "dtl_fonts.h"', '']
    total = 0
    for n in FONTS:
        f = out[n]
        h.append(f'extern const dt_font_t {n};')
        c.append(f'static const dt_glyph_t {n}_g[] = {{')
        for i, (off, w, hh, xo, yo, adv) in enumerate(f['glyphs']):
            code = f['first'] + i
            label = chr(code) if 0x20 < code < 0x7F and chr(code) != '\\' else hex(code)
            c.append(f'  {{{off:5d},{w:3d},{hh:3d},{xo:3d},{yo:3d},{adv:3d}}}, // {label}')
        c.append('};')
        c.append(f'static const uint8_t {n}_b[{len(f["bits"])}] = {{')
        for i in range(0, len(f['bits']), 24):
            c.append('  ' + ','.join(f'0x{b:02x}' for b in f['bits'][i:i + 24]) + ',')
        c.append('};')
        c.append(f'const dt_font_t {n} = {{{n}_g, {n}_b, 0x{f["first"]:02x}, 0x{f["last"]:02x}, {f["height"]}, {f["ascent"]}, {f["rle"]}}};')
        c.append('')
        size = len(f['bits']) + 7 * len(f['glyphs'])
        was = len(fonts[n]['bits']) + 8 * len(fonts[n]['glyphs'])
        total += size
        print(f'{n:14s} {len(f["glyphs"]):3d} characters  {size:5d} bytes (H4 font {was})', file=sys.stderr)
    print(f'total {total} bytes', file=sys.stderr)
    open(OUT_C, 'w').write('\n'.join(c) + '\n')
    open(OUT_H, 'w').write('\n'.join(h) + '\n')


if __name__ == '__main__':
    main()
