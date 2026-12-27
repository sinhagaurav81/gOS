#include "shell.h"
#include "screen.h"
#include "keyboard.h"

#define INPUT_BUFFER_SIZE 128

static char input_buffer[INPUT_BUFFER_SIZE];

/*
 * Compare two strings.
 * Returns 1 if equal, otherwise 0.
 */
static int string_equals(const char *a, const char *b)
{
    int i = 0;

    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
            return 0;

        i++;
    }

    return a[i] == '\0' && b[i] == '\0';
}

/*
 * Display all available commands.
 */
static void command_help(void)
{
    print("Available commands:\n");
    print("  help       - Display available commands\n");
    print("  clear      - Clear the screen\n");
    print("  about      - About MyOS\n");
    print("  version    - Display OS version\n");
    print("  echo       - Print a message\n");
}

/*
 * Display information about MyOS.
 */
static void command_about(void)
{
    print("MyOS - My Operating System\n\n");
    print("A simple hobby operating system.\n");
    print("Developed from scratch using C and Assembly.\n");
    print("Currently running on 32-bit x86 architecture.\n");
}

/*
 * Display the OS version.
 */
static void command_version(void)
{
    print("MyOS version 0.3\n");
}

/*
 * Execute the entered command.
 */
static int execute_command(char *input)
{
    char *command = input;
    char *arguments;

    /* Ignore leading spaces */
    while (*command == ' ')
    {
        command++;
    }

    /* Empty command */
    if (*command == '\0')
    {
        return 0;
    }

    /*
     * Find the end of the command name.
     * Replace the separating space with '\0'.
     */
    arguments = command;

    while (*arguments != '\0' && *arguments != ' ')
    {
        arguments++;
    }

    if (*arguments == ' ')
    {
        *arguments = '\0';
        arguments++;

        /* Skip spaces before arguments */
        while (*arguments == ' ')
        {
            arguments++;
        }
    }

    /* Command dispatcher */
    if (string_equals(command, "help"))
    {
        command_help();
    }
    else if (string_equals(command, "clear"))
    {
        screen_clear();
	return 1;
    }
    else if (string_equals(command, "about"))
    {
        command_about();
    }
    else if (string_equals(command, "version"))
    {
        command_version();
    }
    else if (string_equals(command, "echo"))
    {
        print(arguments);
        screen_putc('\n');
    }
    else
    {
        print("Unknown command: ");
        print(command);
        print("\nType 'help' to see available commands.\n");
    }
    return 0;
}

/*
 * Initialize shell and display welcome message.
 */
void shell_init(void)
{
    screen_clear();

    screen_set_color(0x0A);

    print("========================================\n");
    print("             Welcome to gOS\n");
    print("========================================\n\n");

    screen_set_color(0x0F);

    print("gOS v0.3\n");
    print("Kernel initialized successfully.\n");
    print("Type 'help' to see available commands.\n\n");
}

/*
 * Main shell input loop.
 */
void shell_run(void)
{
    int index = 0;

    print("gOS> ");

    while (1)
    {
        char c = keyboard_getchar();

        if (c == '\n')
        {
            screen_putc('\n');

            input_buffer[index] = '\0';
	    int screen_was_cleared = execute_command(input_buffer);
            index = 0;
	    if (screen_was_cleared)
	    {
            	print("gOS> ");
	    }
	    else
	    {
	       print("\ngOS> ");
	    }
        }
        else if (c == '\b')
        {
            if (index > 0)
            {
                index--;
                screen_putc('\b');
            }
        }
        else if (c == '\t')
        {
            /* Ignore tabs for now */
        }
        else if (c >= 32 && c <= 126)
        {
            if (index < INPUT_BUFFER_SIZE - 1)
            {
                input_buffer[index++] = c;
                screen_putc(c);
            }
        }
    }
}
