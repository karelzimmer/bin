// ############################################################################
// SPDX-FileComment: Git squashed commit of a local branch
//
// SPDX-FileCopyrightText: Karel Zimmer <info@karelzimmer.nl>
// SPDX-License-Identifier: CC0-1.0
// ############################################################################
// Created with the help of Gemini (Google, 2027).

// ############################################################################
// Includes
// ############################################################################

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


// ############################################################################
// Constants & Types
// ############################################################################

#define BLUE        "\033[1;34m"
#define NORMAL 		"\033[0m"
#define LINE_LEN 	79

typedef struct {
    const char *phase;      // Naam van de fase (NULL als dezelfde fase)
    bool        del_branch; // true = markeren met '*'
    const char *cmd;        // Het git-commando
    const char *desc;       // De toelichting achter '#'
} Step;


// ############################################################################
// Data
// ############################################################################

static const Step STEPS[] = {
    {   "Voorbereiden", true,
        "git branch",
        "noteer de samen te voegen branch" },
    {   NULL, true,
        "branch=",
      "stel de naam van squash branch in" },
    {   NULL, true,
        "git switch main",
        "schakel over naar de main branch" },

    {   "Samenvoegen", false,
        "git merge --squash $branch",
        "voeg squash branch samen met main" },
    {   NULL, false,
        "git commit",
        "stel commit-bericht op in de editor" },
    {   NULL, false,
        "git push origin main",
        "push lokale branch naar de remote" },
    {   NULL, false,
        "git push origin --delete $branch",
        "verwijder de remote squash branch" },

    {   "Opruimen", true,
        "git branch --delete --force $branch",
        "verwijder de lokale squash branch" },
    {   NULL, true,
        "git pull --prune",
        "verwijder oude lokale verwijzingen" }
};

#define STEP_COUNT (sizeof(STEPS) / sizeof(STEPS[0]))


// ############################################################################
// Helper functions
// ############################################################################

static void print_line(void) {
    for (int i = 0; i < LINE_LEN; i++) {
        putchar('*');
    }
    putchar('\n');
}


// ############################################################################
// Main
// ############################################################################

int main(void) {
    if (system("clear -x") != 0) {
        printf("\033[2J\033[H");
    }

    print_line();
    printf(
        "\n"
        "    Git squashed commit in %zu stappen.\n"
        "\n"
        "    Het volgende dient te worden uitgevoerd " BLUE "per repo"
        NORMAL ".\n"
        "    De " BLUE "squash branch" NORMAL
        ": alle stappen éénmalig\n"
        "    De " BLUE "delete branch" NORMAL
        ": stappen gemerkt met *\n"
        "\n",
        STEP_COUNT
        );
    print_line();

    for (size_t i = 0; i < STEP_COUNT; i++) {
        if (STEPS[i].phase != NULL) {
            printf("\n" BLUE "%s" NORMAL "\n", STEPS[i].phase);
        }
        printf(
            " %c %zu. %-35s # %s\n",
            STEPS[i].del_branch ? '*' : ' ',
            i + 1,
            STEPS[i].cmd,
            STEPS[i].desc
            );
    }

    putchar('\n');
    print_line();

    return 0;
}
