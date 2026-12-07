#include <stdio.h> 
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define NUMBER_PASSWORDS 10000000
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


int passwordStrength(const char password[]) { //optimized passwordStrength detector
    int score = 0;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int length = strlen(password);

    if (length>=12) {
        score++;
    }
    for (int i = 0; i < length; i++) { //three loops in baseline combined into one
        char c = password[i];

        if(isupper(c)) {
            uppercase = 1;
        }
        else if(islower(c)) {
            lowercase = 1;
        }
        else if(isdigit(c)) {
            number = 1;
        }
        if (uppercase && lowercase && number) { //early loop termination - if all three types are found, no need to continue searching
        break;
        }
    }

    score = score + uppercase + lowercase + number;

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
    srand(40); //ensure random passwords are consistent across multiple runs (to compare base and optimized versions)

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

    free(passwords); //free all allocated memory before finishing
    passwords = NULL;

    return 0;
    
}

