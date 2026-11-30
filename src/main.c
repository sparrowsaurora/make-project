#include "options.h"
#include "presets.h"
#include "structure.h"

#define ENV_PRESETS_DIR_NAME "MP_PRESETS_DIR"

const char* getPresetsDir() {
    // check env
    const char* presetsDir = getenv(ENV_PRESETS_DIR_NAME);
    if (!presetsDir) {
        fprintf(stderr, "\"MP_PRESETS_DIR\" is not defined as an environment variable");
        exit(EXIT_FAILURE);
    }
    return presetsDir;
}

const preset_t* select_preset(int index, preset_node *presets_head) {
    // preset_t* preset = &presets_head;
    for (int i = 1; i <= index; i++) {
        presets_head = presets_head->next;
    }
    return &presets_head->preset;
}

int main(int argc, char** argv) {
    const char* PRESETS_DIR = getPresetsDir(); 
    
    preset_node* presets_head = NULL;
    if (false == load_presets(&presets_head, PRESETS_DIR)) {
        fprintf(stderr, "Error Loarding presets");
        exit(EXIT_FAILURE);
    }

    printf("presets loaded\n");
    print_list(presets_head);

    choices_t choices = get_preset_choices(presets_head);
    puts("gathered choices");

    options opts;
    if (get_options(&opts, argc, argv, choices) == false) return EXIT_SUCCESS;

    show_opts(&opts, choices);
    
    preset_t* preset = select_preset(opts.lang, presets_head);

    show_preset(preset);

    if (false == build(preset)) {
        fprintf(stderr, "Error Building starter project");
        exit(EXIT_FAILURE);
    }

    printf("success\n");

    free_preset_list(presets_head);
    return EXIT_SUCCESS;
}
