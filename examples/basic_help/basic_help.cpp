/* Basic Help example (C++)
 *
 * This file is a basic example of how to use the help.h header from C++.
 * Note that you do not need to define the --help flag —
 * it is added automatically by help_parse().
 */

#include <iostream>

#define HELP_IMPLEMENTATION
#include "../../help.h"

static void register_options()
{
    /* Options that take a value */
    help_add_option("Options", "--print", "-p", "Print the given message");

    /* Boolean flags */
    help_add_flag("Options", "--input",  "-i", "Enable input mode");
    help_add_flag("Options", "--version", "-v", "Print version and exit");

    /* Subcommands */
    help_add_command("Subcommands", "<some_command>", "Execute this command");

    help_add_command("Subcommands", "<some_command_2>", "Another Subcommand");

    /* Long text */
    help_add_text("Text", 
                  "Prints long text. This can be used to explain what the tool does\n"
                  "Use \\n for the newline and make sure you do not add \',\' \n"
                  "Have fun\n"
    );
}

int main(int argc, char** argv)
{
    register_options();

    if (help_parse(argc, argv) != 0)
        return 1;   // parse already printed the error + help

    // --help is handled inside help_parse() and exits

    if (help_was_called("--version") || help_was_called("-v")) {
        std::cout << "example 1.0.0\n";
        return 0;
    }

    if (help_was_called("--print") || help_was_called("-p")) {
        const char* msg = help_get_value("--print");
        if (!msg)
            msg = help_get_value("-p");

        if (msg)
            std::cout << "Printing: " << msg << '\n';
        else
            std::cout << "Printing: (no value given)\n";
    }

    if (help_was_called("--input") || help_was_called("-i")) {
        std::cout << "Input mode enabled\n";
    }

    // Optional cleanup (not required – OS reclaims memory on exit)
    help_free_all();
    return 0;
}
