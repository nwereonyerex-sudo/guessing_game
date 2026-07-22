#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main(void) {
    int lower, upper;

    /* Prompt for bounds until both parse as integers and lower < upper */
    while (1) {
        printf("Enter lower bound: ");
        if (scanf("%d", &lower) != 1) {
            printf("Invalid input. Please enter an integer.\n");
            while (getchar() != '\n');
            continue;
        }

        printf("Enter upper bound: ");
        if (scanf("%d", &upper) != 1) {
            printf("Invalid input. Please enter an integer.\n");
            while (getchar() != '\n');
            continue;
        }

        if (lower >= upper) {
            printf("Lower bound must be less than upper bound. Try again.\n\n");
            continue;
        }

        break;
    }

    srand((unsigned int)time(NULL));
    int range = upper - lower + 1;
    int target = lower + rand() % range;

    /* Binary search needs ceil(log2(range)) guesses to pin down one of
       `range` values; add one guess of slack for the player. */
    int maxAttempts = (int)ceil(log2((double)range)) + 1;

    int attemptsUsed = 0;
    int guess;
    int guessedCorrectly = 0;

    printf("\nI'm thinking of a number between %d and %d.\n", lower, upper);
    printf("You have %d attempts to guess it.\n", maxAttempts);

    while (attemptsUsed < maxAttempts) {
        printf("\nAttempts remaining: %d\n", maxAttempts - attemptsUsed);
        printf("Enter your guess: ");

        if (scanf("%d", &guess) != 1) {
            printf("Invalid input. Please enter an integer.\n");
            while (getchar() != '\n');
            continue;
        }

        if (guess < lower || guess > upper) {
            printf("Guess out of range [%d, %d]. Try again.\n", lower, upper);
            continue;
        }

        attemptsUsed++;

        if (guess == target) {
            guessedCorrectly = 1;
            break;
        } else if (guess < target) {
            printf("Too low!\n");
        } else {
            printf("Too high!\n");
        }
    }

    if (guessedCorrectly) {
        printf("\nCongratulations! You guessed the number %d in %d attempt%s.\n",
               target, attemptsUsed, attemptsUsed == 1 ? "" : "s");
    } else {
        printf("\nGame over! You've used all your attempts. The correct number was %d.\n",
               target);
    }

    return 0;
}
