#ifndef SCREEN_H
#define SCREEN_H

void screen_clear(void);
void screen_set_color(unsigned char color);
void screen_putc(char c);
void print(const char *str);
void print_at(const char *str, int x, int y);

#endif
