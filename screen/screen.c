#include "screen.h"
//A Hex memory address. On x86 machines in standerd 80*25 textmode, the graphics  hardware maps the physical RAM region directly to the screen.
//When your OS kernel writes to 0xB8000, the characters appear directly on the monitor. each character cell on the
// 80x25 screen takes 2 bytes(16 bits). Byte 0: The ASCII character code; Byte 1: The color atteribute(4bits for 
// backgroud color, 4 bits for foreground text color)
#define VGA_MEMORY 0xB8000

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

//volatile tess the compiler: "Do not optimize away or reorder reads and writes to this momory address."
static volatile unsigned short *video_memory =
    (volatile unsigned short *)VGA_MEMORY;

static int cursor_x = 0;
static int cursor_y = 0;

static unsigned char current_color = 0x0F;


// Write data to an x86 I/O port
static inline void outb(unsigned short port, unsigned char value)
{
    __asm__ volatile (
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}


// Update hardware cursor position
static void update_cursor(void)
{
    unsigned short position =
        cursor_y * SCREEN_WIDTH + cursor_x;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(position & 0xFF));

    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)(position >> 8));
}


// Clear screen
void screen_clear(void)
{
    unsigned short blank =
        ((unsigned short)current_color << 8) | ' ';

    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++)
    {
        video_memory[i] = blank;
    }

    cursor_x = 0;
    cursor_y = 0;

    update_cursor();
}


// Change text color
void screen_set_color(unsigned char color)
{
    current_color = color;
}


// Scroll screen upward
static void scroll_screen(void)
{
    for (int i = 0; i < (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; i++)
    {
        video_memory[i] = video_memory[i + SCREEN_WIDTH];
    }

    unsigned short blank =
        ((unsigned short)current_color << 8) | ' ';

    for (int i = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH;
         i < SCREEN_WIDTH * SCREEN_HEIGHT;
         i++)
    {
        video_memory[i] = blank;
    }

    cursor_y = SCREEN_HEIGHT - 1;
}


// Print one character
void screen_putc(char c)
{
    if (c == '\n')
    {
        cursor_x = 0;
        cursor_y++;
    }
    else if (c == '\r')
    {
        cursor_x = 0;
    }
    else if (c == '\b')
    {
        if (cursor_x > 0)
        {
            cursor_x--;
        }
        else if (cursor_y > 0)
        {
            cursor_y--;
            cursor_x = SCREEN_WIDTH - 1;
        }

        video_memory[cursor_y * SCREEN_WIDTH + cursor_x] =
            ((unsigned short)current_color << 8) | ' ';
    }
    else
    {
        video_memory[cursor_y * SCREEN_WIDTH + cursor_x] =
            ((unsigned short)current_color << 8) | (unsigned char)c;

        cursor_x++;

        if (cursor_x >= SCREEN_WIDTH)
        {
            cursor_x = 0;
            cursor_y++;
        }
    }

    if (cursor_y >= SCREEN_HEIGHT)
    {
        scroll_screen();
    }

    update_cursor();
}


// Print string
void print(const char *str)
{
    while (*str)
    {
        screen_putc(*str);
        str++;
    }
}


// Print at a particular screen position
void print_at(const char *str, int x, int y)
{
    if (x < 0 || x >= SCREEN_WIDTH ||
        y < 0 || y >= SCREEN_HEIGHT)
    {
        return;
    }

    cursor_x = x;
    cursor_y = y;

    print(str);
}

