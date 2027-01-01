// ############################################################################
// SPDX-FileComment: Delete kz GPG files
//
// SPDX-FileCopyrightText: Karel Zimmer <info@karelzimmer.nl>
// SPDX-License-Identifier: CC0-1.0
// ############################################################################
// Created with the help of Gemini (Google, 2027).


// ############################################################################
// Includes
// ############################################################################

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


// ############################################################################
// Constants
// ############################################################################

static const char *const FILES[] = {
    "kz-install-gpg.sh",
    "kz-setup-gpg.sh",
};


// ############################################################################
// Main
// ############################################################################

int main(void) {
    const char *home = getenv("HOME");
    int status = EXIT_SUCCESS;

    if (!home || chdir(home) != 0) {
        perror("HOME");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < sizeof(FILES) / sizeof(FILES[0]); i++) {
        if (remove(FILES[i]) == 0) {
            printf("removed '%s/%s'\n", home, FILES[i]);
        } else {
            fprintf(stderr, "rm: cannot remove '%s/%s': %s\n", home, FILES[i],
                    strerror(errno));
            status = EXIT_FAILURE;
        }
    }

    printf("\n");
    printf("Use \"kzgpgdecrypt\" to decrypt the kz GPG files.\n");
    printf("Use \"kzgpgsign\" to sign the kz GPG files.\n");

    return status;
}
