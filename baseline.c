#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define NUMBER_PASSWORDS 10000
#define MAX_LENGTH 30

int weak = 0;
int medium = 0;
int strong = 0;
int very_strong = 0;

char (*passwords)[MAX_LENGTH] = NULL;

void generatePasswords() {

    const char characters[] =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";

    int characterCount = sizeof(characters) - 1;

    for (int i = 0; i < NUMBER_PASSWORDS; i++) {

        int length = 5 + rand() % 26;

        for (int j = 0; j < length; j++) {
            passwords[i][j] =
                characters[rand() % characterCount];
        }

        passwords[i][length] = '\0';
    }
}


int passwordStrength(const char password[]) {
    int score = 0;
    int length = strlen(password);

    if (length>=12) {
        score++;
    }

    int uppercase = 0;
    for (int i = 0; i<length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        }
    }

    if (uppercase == 1) {
        score++;
    }

    int lowercase = 0;
    for (int i = 0; i<length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
        }
    }

    if (lowercase == 1) {
        score++;
    }

    int number = 0;
    for (int i = 0; i<length; i++) {
        if (isdigit(password[i])) {
            number = 1;
        }
    }

    if (number == 1) {
        score++;
    }

    return score;
}

double measure_time() {
    clock_t start = clock();

    for (int i = 0; i < NUMBER_PASSWORDS; i++) {
        int strength = passwordStrength(passwords[i]);

        if (strength <= 1) {
            weak++;
        }
        else if (strength == 2) {
            medium++;
        }
        else if (strength == 3) {
            strong++;
        }
        else {
            very_strong++;
        }
    }

    clock_t end = clock();

    return ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

int main() {
    srand(40);

    passwords = malloc(NUMBER_PASSWORDS * sizeof(*passwords));

    if (passwords == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    generatePasswords();


    double execution_time = measure_time();

    
    printf("STRENGTH ANALYSIS\n\n");
    printf("Weak: %d\n", weak);
    printf("Medium: %d\n", medium);
    printf("Strong: %d\n", strong);
    printf("Very Strong: %d\n\n", very_strong);

    printf("Execution Time: %.6f milliseconds\n", execution_time);

    free(passwords);
    passwords = NULL;

    return 0;
}