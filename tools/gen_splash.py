#!/usr/bin/env python3
"""Convert a photo to firmware/hello/splash.c (160x128, 16-color RGB565).

Cover-crops to 160x128, median-cut quantizes to 16 colors, packs two
pixels per byte (low nibble = left/first pixel, high nibble = second),
matching lcd_blit_splash() in hello.c.
"""
import sys
from PIL import Image

W, H = 160, 128

def rgb565(r, g, b):
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

def main(src, dst):
    q = Image.open(src).convert("RGB")
    scale = max(W / q.width, H / q.height)
    q = q.resize((round(q.width * scale), round(q.height * scale)), Image.LANCZOS)
    q = q.crop(((q.width - W) // 2, (q.height - H) // 2,
                (q.width - W) // 2 + W, (q.height - H) // 2 + H))
    q = q.quantize(colors=16, method=Image.MEDIANCUT,
                   dither=Image.FLOYDSTEINBERG)
    pal_rgb = q.getpalette()[:48]
    # Build RGB565 palette; unused entries keep a deterministic fallback.
    entries = []
    for i in range(16):
        if i * 3 + 2 < len(pal_rgb):
            r, g, b = pal_rgb[i * 3:i * 3 + 3]
            entries.append(rgb565(r, g, b))
        else:
            entries.append(0)
    # Map quantized indices through the palette (identity for P mode).
    px = q.load()
    used = set()
    rows = []
    for yy in range(H):
        row = []
        for xx in range(0, W, 2):
            row.append((px[xx, yy] & 0xF) | ((px[xx + 1, yy] & 0xF) << 4))
            used.add(px[xx, yy]); used.add(px[xx + 1, yy])
        rows.append(row)
    lines = []
    lines.append('#include "splash.h"\n')
    lines.append('const uint16_t splash_palette[16] = {')
    lines.append('    ' + ','.join(f'0x{v:04x}' for v in entries) + ',')
    lines.append('};\n')
    lines.append(f'const uint8_t splash_pixels[{W * H // 2}] = {{')
    for i in range(0, len(rows), 8):
        chunk = []
        for r in rows[i:i + 8]:
            chunk.extend(f'0x{v:02x}' for v in r)
        lines.append('    ' + ','.join(chunk) + ',')
    lines.append('};')
    with open(dst, 'w') as f:
        f.write('\n'.join(lines) + '\n')
    print(f'wrote {dst}: {W}x{H}, {len(used)} colors used')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
