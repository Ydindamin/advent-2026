#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define INPUT_LINES 1
#define BUFFER_LENGTH 52
#define NUM_BUTTONS 9
#define COMBO_DEPTH 3
#define DISPLAY_WIDTH 16
#define RECURSION_LIMIT 10000

int deepest_level = 0;


typedef struct DisplayNumber {
    int value;
    char text[5];
    struct DisplayNumber* root;
    struct DisplayNumber* prev_node;
    struct DisplayNumber* next_node;
    struct DisplayNumber* button_links[NUM_BUTTONS];
} DisplayNumber;

void strip_brackets(char* button) {
    char* new_txt = malloc(sizeof(char) * (1+strlen(button)));
    snprintf(new_txt, strlen(button)-1, "%s", button+sizeof(char));
    strcpy(button, new_txt);
    free(new_txt);
}

int btn_multiply(char* input, const char* button_txt) {
    int A = atoi(input);
    int B = button_txt[1] - '0';
    itoa(A*B, input, 10);
    return A*B;
}

int btn_divide(char* input, const char* button_txt) {
    int A = atoi(input);
    int B = button_txt[1] - '0';
    itoa(A/B, input, 10);
    return A/B;
}

int btn_octal(char* input) {
    itoa(atoi(input), input, 8);
    return atoi(input);
}

int btn_backspace(char* input) {
    if (strcmp(input, "0") == 0) return 0;
    if (strlen(input) == 1) {
        input[0] = '0';
        return 0;
    }
    char* temp_string = malloc(sizeof(char) * (strlen(input)));
    snprintf(temp_string, strlen(input), "%s", input);
    strcpy(input, temp_string);
    free(temp_string);
    return atoi(input);
}

int btn_digit(char* input, const char* button_txt) {
    if (strcmp(input, "0") == 0) {
        strcpy(input, button_txt);
        return atoi(input);
    }
    sprintf(input, "%s%s", input, button_txt);
    return atoi(input);
}

int btn_replace(char* input, const char* button_txt) {
    char A = button_txt[0];
    char B = button_txt[3];
    for (int i=0; i<strlen(input); i++) {
        if (input[i] == A)  input[i] = B;
    }
    return atoi(input);
}

int press_button(char* input, const char* button_txt) {
    if (strlen(input) == 0) {
        printf("\nERROR: INPUT STRING IS EMPTY! SETTING TO '0'...\n\n");
        strcpy(input, "0");
        return 0;
    }
    // math operation buttons have operator in first char
    if (button_txt[0] == '*')  return btn_multiply(input, button_txt);
    if (button_txt[0] == '/')  return btn_divide(input, button_txt);
    // 'oct' and 'bksp' have letters in first char
    if (button_txt[0] == 'o')  return btn_octal(input);
    if (button_txt[0] == 'b')  return btn_backspace(input);
    // otherwise, button is either number input (len==1) or number replacement (len==4)
    if (strlen(button_txt) == 1)  return btn_digit(input, button_txt);
    if (strlen(button_txt) == 4)  return btn_replace(input, button_txt);
    printf("\nERROR: FELL THROUGH BUTTON INTERPRETER!\nUNKNOWN BUTTON='%s'\n\n\n", button_txt);
    return -1;
}

bool display_is_new_result(const char* this_display, const int* results, const int num_results) {
    if (num_results == 0) return true;
    // printf("sizeof(results)=%d\tsizeof(int)=%d\tnum_results=%d\n", sizeof(results), sizeof(int), num_results);
    int display_number = atoi(this_display);
    for (int i=0; i<num_results; i++)  if (results[i] == display_number)  return false;
    return true;
}



DisplayNumber* get_last_node(DisplayNumber* root) {
    DisplayNumber* current_node = root;
    int safety_int = 0;
    while (safety_int < 1000000) {
        if (current_node->next_node == NULL)  return current_node;
        current_node = current_node->next_node;
        safety_int++;
    }
    printf("\nERROR: MAX DEPTH REACHED IN get_last_node()!\n\n");
    return NULL;
}

DisplayNumber* get_node_by_value(DisplayNumber* root, int target_value) {
    DisplayNumber* current_node = root;
    while (current_node != NULL) {
        if (current_node->value == target_value)  return current_node;
        current_node = current_node->next_node;
    }
    return NULL;
}

void initialize_DisplayNumber(DisplayNumber* root, DisplayNumber* self, char** button_set, int new_value) {
    printf("initializing with value %d...\n", new_value);
    // printf("\tsetting value...\n");
    self->value = new_value;
    // printf("\tsetting text...\n");
    itoa(new_value, self->text, 10);
    // printf("\tsetting prev_node...\n");
    if (self == root)  self->prev_node = NULL;
    else  self->prev_node = get_last_node(root);
    // printf("\tlinking from last_node...\n");
    if (self->prev_node != NULL) (self->prev_node)->next_node = self;
    // printf("\tsetting next_node...\n");
    self->next_node = NULL;
    // printf("\tsetting button links...\n");
    for (int i=0; i<NUM_BUTTONS; i++)  self->button_links[i] = NULL;
}

void branch(const DisplayNumber* root, char** button_set, DisplayNumber* trunk, int level) {
    if (level > deepest_level)  deepest_level = level;
    if (level > RECURSION_LIMIT) {
        printf("\nHALTING! REACHED RECURSION LEVEL %d!\n\n", RECURSION_LIMIT);
        return;
    }
    for (int i=0; i<NUM_BUTTONS; i++) {
        char dummy_input[5] = "\0";
        strncpy(dummy_input, trunk->text, 4);
        int result = press_button(dummy_input, button_set[i]);
        if (result < 0) {
            printf("Level %d: %d failed to branch %s (result<0)\n", level, trunk->value, button_set[i]);
            continue;
        }
        if (result > 9999) {
            // printf("Level %d: %d failed to branch %s (result>9999)\n", level, trunk->value, button_set[i]);
            continue;
        }
        DisplayNumber* branch_target = get_node_by_value(root, result);
        if (branch_target != NULL) {
            trunk->button_links[i] = branch_target;
            // printf("Level %d: %d's branch %d via %s already exists\n", level, trunk->value, result, button_set[i]);
            continue;
        }
        printf("Level %d: %d branched successfully to %d with %s\n", level, trunk->value, result, button_set[i]);
        DisplayNumber* new_number = malloc(sizeof(DisplayNumber));
        initialize_DisplayNumber(root, new_number, button_set, result);
        branch(root, button_set, new_number, ++level);
        continue;
    }
    return;
}

void free_all_nodes(DisplayNumber* root) {
    DisplayNumber* current_node = get_last_node(root);
    while (current_node->prev_node != NULL) {
        current_node = current_node->prev_node;
        free(current_node->next_node);
    }
    free(current_node);
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////// ENTER MAIN ///////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////


int main() {    
    char* buffer = malloc(sizeof(char) * BUFFER_LENGTH);
    char** buttons = malloc(sizeof(char*) * NUM_BUTTONS);
    FILE* input_file = fopen(INPUT_FILENAME, "r");
    if (input_file==NULL) {
        perror("ERROR: COULD NOT OPEN INPUT FILE!\nENSURE 'input.txt' EXISTS IN WORKING DIRECTORY\n\n");
        return 1; // ERROR CODE 1: input file error
    }

    int line = 0;
    while (fgets(buffer, BUFFER_LENGTH, input_file) != NULL) {
        line++;
    }
    printf("Copied %d lines.\n", line);

    char* token = strtok(buffer, " ");
    int button = 0;
    while (token != NULL) {
        // printf("token%d=\t%s\n", button, token);
        buttons[button] = malloc(sizeof(char) * (1+strlen(token)));
        strcpy(buttons[button], token);
        // printf("button%d=\t%s\n", button, buttons[button]);
        strip_brackets(buttons[button]);
        printf("button%d=\t%s\n", button, buttons[button]);
        button++;
        token = strtok(NULL, " ");
    }
    free(buffer);
    fclose(input_file);
    
    char* display = malloc(sizeof(char) * DISPLAY_WIDTH);
    strcpy(display, "0");

    int total_combos = NUM_BUTTONS;
    for (int i=1; i<COMBO_DEPTH; i++) {
        total_combos *= NUM_BUTTONS;
    }
    printf("\n%d-button combinations = %d^%d = %d\n", COMBO_DEPTH, NUM_BUTTONS, COMBO_DEPTH, total_combos);

    int num_results = 0;
    int* results = malloc(0);
    int* iteration = malloc(sizeof(int) * COMBO_DEPTH);
    for (int i=0; i<COMBO_DEPTH; i++) {
        iteration[i] = 0;
    }

    int cycle = 0;
    while (cycle<total_combos) {

        // print debug info:
        char this_display[DISPLAY_WIDTH] = "0\0";
        printf("BEGIN CYCLE %d (", cycle);
        for (int i=0; i<COMBO_DEPTH; i++) {
            printf(" %d", iteration[i]);
        }
        printf(" ):\n");
        
        // press buttons for current cycle:
        for (int i=0; i<COMBO_DEPTH; i++) {
            press_button(this_display, buttons[iteration[i]]);
            printf("pressed %s\tdisplay:%s\n", buttons[iteration[i]], this_display);
        }
        printf("RESULTING DISPLAY:%s\n", this_display);

        // check and store result:
        if (display_is_new_result(this_display, results, num_results)) {
            int* temp_results = realloc(results, sizeof(int) * ++num_results);
            if (temp_results == NULL) {
                printf("\nERROR: FAILED TO REALLOCATE RESULTS MEMORY!\n\n");
                free(iteration);
                free(results);
                free(display);
                free(buttons);
                return 2; // ERROR CODE 2: realloc() failed
            }
            results = temp_results;
            results[num_results-1] = atoi(this_display);
            printf("NEW RESULT (%d)!\n", results[num_results-1]);
        }

        printf("\n");

        // iterate to next cycle's combo:
        iteration[0]++;
        for (int i=0; i<COMBO_DEPTH; i++) {
            if (iteration[i] == NUM_BUTTONS) {
                if (i==COMBO_DEPTH-1) {
                    printf("END CYCLE REACHED.\n");
                    break;
                }
                iteration[i] = 0;
                iteration[i+1]++;
            }
        }

        cycle++;
    }
    
    printf("\nTOTAL UNIQUE RESULTS = %d\n", num_results);

    int result_sum = 0;
    for (int i=0; i<num_results; i++)  result_sum += results[i];

    printf("\nPART ONE: SUM OF ALL UNIQUE RESULTS = %d\n", result_sum);
    // DEBUG: print all unique results
    // for (int i=0; i<num_results; i++) {
    //     printf("\t%d:%d\n", i, results[i]);
    // }
    printf("\n");

    free(iteration);
    free(results);
    free(display);



    printf("\nBEGINNING PART TWO...\n\ncreating root...\n");
    DisplayNumber* DisplayNumber_0 = malloc(sizeof(DisplayNumber));
    printf("created... initializing...\n");
    initialize_DisplayNumber(DisplayNumber_0, DisplayNumber_0, buttons, 0);
    printf("initialized... branching...\n");
    branch(DisplayNumber_0, buttons, DisplayNumber_0, 0);
    // DisplayNumberListNode* list_root = malloc(sizeof(DisplayNumberListNode));
    // initialize_DisplayNumberListNode();

    printf("\nDEEPEST RECURSION LEVEL=%d\n", deepest_level);

    int big_sum = 0;
    DisplayNumber* current_node = DisplayNumber_0;
    while (current_node != NULL) {
        big_sum += current_node->value;
        current_node = current_node->next_node;
    }

    printf("\nSUM OF ALL UNIQUE NUMBERS: %d\n\n", big_sum);






    // DisplayNumberListNode* current_node = list_root;
    // while (current_ptr != NULL) {
    //     DisplayNumberListNode* next_ptr = current_ptr->next_node;
    //     DisplayNumber* this_number = current_ptr->self;
    // }
    // free(root);
    for (int i=0; i<button; i++) {
        // printf("button %d/%d:\t", i+1, button);
        free(buttons[i]);
        // printf("freed.\n");
    }
    free(buttons);
}