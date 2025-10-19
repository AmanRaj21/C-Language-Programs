#include <stdio.h>
#include <stdlib.h>
#include <regex.h>

int main() {
    char text[1000];
    char pattern[100];

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    printf("Enter regex pattern: ");
    fgets(pattern, sizeof(pattern), stdin);

    // Remove newline character from fgets
    if (text[strlen(text)-1] == '\n') text[strlen(text)-1] = '\0';
    if (pattern[strlen(pattern)-1] == '\n') pattern[strlen(pattern)-1] = '\0';

    regex_t regex;
    regmatch_t matches[1];

    if (regcomp(&regex, pattern, REG_EXTENDED) != 0) {
        printf("Could not compile regex\n");
        return 1;
    }

    char *ptr = text;
    int match_count = 0;
    while (regexec(&regex, ptr, 1, matches, 0) == 0) {
        int start = matches[0].rm_so;
        int end = matches[0].rm_eo;

        for (int i = start; i < end; i++)
            putchar(ptr[i]);
        printf("\n");

        ptr += end; // Move pointer forward
        match_count++;
    }

    if (match_count == 0)
        printf("No matches found.\n");

    regfree(&regex);
    return 0;
}
