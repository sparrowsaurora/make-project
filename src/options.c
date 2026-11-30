#include "options.h"

const char* get_name(int argc, char** argv, choices_t choices) {
    // if no first arg or more than 1 arg -> usage message -> exit
    if (argc != (PROGRAM_NAME_ARG + 1)) {
        printf("usage msg\n");
        exit(EXIT_FAILURE);
    }
    // return first arg
    return argv[PROGRAM_NAME_ARG];
}

supported_langs_t get_language(choices_t choices) {
    int choice_count = ARRAY_SIZE(choices.choices);
    // printf("%d >>>>>>>>>>>>\n", choice_count);
    
    int real_choice_count = 0;
    for (int i = 0; i < (choice_count); ++i) {
        if (choices.choices[i] == NULL) break;
        real_choice_count++;
        printf("%d\t%s\n", (i + 1), choices.choices[i]);
    }
    // printf("%d >>>>>>>>>>>>\n", real_choice_count);

    char* line = NULL;
    size_t size = 0;
    int option;
    do {
        printf("Select your language using their index. >> ");
        getline(&line, &size, stdin);
        option = atoi(line);
        // add more guards
    } while (option < 1 || option > real_choice_count);
    // while option is less than 0 or more than choice count redo loop, else exit
    /// check for is aphabetical, or is symbolic
    free(line);

    // render window to use up and down arrows to see different options?
    const supported_langs_t lang = (supported_langs_t)(option - 1);
    return lang;
}

const char* language_to_string(supported_langs_t lang, choices_t choices) { return choices.choices[(int)lang]; }

bool ask_boilerplate(void) {
    // render window to use up and down arrows to see different options?
    char* buffer = NULL;
    size_t size = 0;

    while (true) {
        printf("should boilerplate be added to files? >> ");
        if (getline(&buffer, &size, stdin) == -1) {
            // error out
        }
        // add more guards
        // if N variant: no
        if (buffer[0] == 'n' || buffer[0] == 'N') {
            free(buffer);
            return false;
        }
        // if Y variant || enter: yes
        if (buffer[0] == 'y' || buffer[0] == 'Y') {
            free(buffer);
            return true;
        }

        // else ask again
    }
    // while option is less than 0 or more than choice
}

bool check_help_command(int* argc, char*** argv) {
    if (*argc < 1) return false;
    if (strcmp((*argv)[1], "--help") == 0) return true;
    return false;
}

void print_help() {
    const char* help_msg = "mp [make project] 1.0\n\n"\
    "Usage: mp [project name]\n";
    puts(help_msg);
}

bool get_options(options* opts_pointer, int argc, char** argv, choices_t choices) {
    if(check_help_command(&argc, &argv) == true) {
        print_help();
        return false;
    }
    opts_pointer->name = get_name(argc, argv, choices);
    opts_pointer->lang = get_language(choices);
    opts_pointer->wants_boilerplate = ask_boilerplate();
    return true;
}

void show_opts(options* opts, choices_t choices) {
    printf("name: %s, lang: %s, boilerplate: %s\n", opts->name, language_to_string(opts->lang, choices),
           (opts->wants_boilerplate ? "true" : "false"));
}