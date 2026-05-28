void resize48(uint8_t* src, uint8_t* dst) {
  for (int y = 0; y < 48; y++) {
    for (int x = 0; x < 48; x++) {

      int sx = x * 160 / 48;
      int sy = y * 120 / 48;
      int i = (sy * 160 + sx) * 2;

      uint16_t p = (src[i] << 8) | src[i + 1];

      uint8_t r = ((p >> 11) & 31) << 3;
      uint8_t g = ((p >> 5) & 63) << 2;
      uint8_t b = (p & 31) << 3;

      int o = (y * 48 + x) * 3;
      dst[o]     = r;
      dst[o + 1] = g;
      dst[o + 2] = b;
    }
  }
}