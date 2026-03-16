/* CalculateMortgageSecureRetry.c
   Practical 4, Part 2 (b)
   Secure mortgage calculation with input validation and retry mechanism
   Anshika Upadhyay

Question 1: Why limit retry attempts?

- What security risk exists if a program allows unlimited retry attempts?
  If a program allows unlimited retries, an attacker or malicious script
  can keep sending invalid or crafted inputs indefinitely. This keeps the
  program running forever, consuming CPU and memory resources. It also
  gives an attacker unlimited chances to try different inputs to find
  values that cause unexpected behaviour or exploits.

- How could an attacker exploit unlimited retries?
  Denial of Service (DoS) attack - an attacker could write an automated
  script that continuously sends invalid inputs, keeping the program
  running and consuming system resources. If many instances of the
  program are running simultaneously, this could slow down or crash
  the entire system. Unlimited retries also give attackers unlimited
  attempts to probe the program for weaknesses.

- What is a reasonable number of retry attempts?
  3 attempts is a reasonable limit. It gives a genuine user enough
  chances to correct a typing mistake, but is low enough to prevent
  automated attacks from running for long. Banks and secure systems
  commonly use 3 attempts (e.g. ATM PIN entry) before locking out.

Question 2: Loop Design for Retries

- What type of loop is best for retry logic?
  A while loop is best for retry logic. It checks the condition
  BEFORE each iteration, so if the first input is valid, the loop
  exits immediately without unnecessary iterations.
  A do-while would also work but always executes at least once
  even if the condition is already false.
  A for loop is less readable for retry logic as the condition
  involves two variables (attempts and validity).

- What two conditions should continue the loop?
  1. attempts < MAX_ATTEMPTS - stop if user has used all attempts
  2. !inputValid - stop if valid input has been received
  Both conditions must be true to continue:
  while (attempts < MAX_ATTEMPTS && !inputValid)

- When should the loop stop?
  The loop should stop when EITHER condition becomes false:
  1. Valid input is received (inputValid becomes true)
  2. The user has used all MAX_ATTEMPTS attempts
  This ensures the loop always terminates and cannot run forever.

Question 3: Implementing Retry Logic

- What should happen if readSalaries fails?
  Increment attempts, display an invalid input format error message,
  display how many attempts remain, then use continue to skip to
  the next loop iteration so the user can try again.

- What should happen if validateSalary fails?
  Increment attempts, display a message telling the user the valid
  salary range, display how many attempts remain, then use continue
  to skip to the next loop iteration so the user can try again.

- How do you inform the user of remaining attempts?
  Calculate remaining = MAX_ATTEMPTS - attempts and display it:
  printf("Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);

- What keyword continues to the next loop iteration?
  The continue keyword skips the rest of the current loop body
  and jumps straight to the next iteration of the while loop.

Question 4: Handling Maximum Attempts Exceeded

- After the retry loop exits, how do you know if the user exceeded
  maximum attempts?
  After the loop exits, check two things:
  1. attempts >= MAX_ATTEMPTS means all attempts were used up
  2. !inputValid means no valid input was ever received
  If both are true, the user exceeded the maximum attempts.
  e.g. if (attempts >= MAX_ATTEMPTS && !inputValid)

- What should the program do if maximum attempts are exceeded?
  The program should display a clear message telling the user that
  the maximum attempts have been exceeded, then return 1 from main
  to indicate the program exited with an error. This prevents the
  program from continuing with invalid or uninitialised data.

Question 5: Calculating After Successful Input

- If the loop exits with valid input, what happens next?
  If inputValid is true, the loop exited because valid salaries were
  received. The program should proceed to call calculateMortgage
  with the validated salary values to compute the mortgage amount.

- Should you still check the calculateMortgage return value?
  Yes, always. Even though the salaries have been validated,
  calculateMortgage still performs overflow checks internally.
  It returns -1 if overflow would occur during multiplication
  or addition. Always checking the return value is good defensive
  programming practice - never assume a function succeeded without
  checking its return value.
*/

#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

// Maximum number of retry attempts allowed
#define MAX_ATTEMPTS 3

// Function declarations
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);
bool validateSalary(double salary);
bool readSalaries(double *salary1, double *salary2);
double calculateMortgage(double salary1, double salary2);

int main() {
    double salary1, salary2, mortgage;

    // Declare attempts counter and validity flag
    int attempts = 0;
    bool inputValid = false;

    // While loop with two conditions
    while (attempts < MAX_ATTEMPTS && !inputValid) {

        printf("Enter two salaries separated by a space:\n");

        // Call readSalaries - if it fails increment attempts,
        // display error and remaining attempts, then continue
        if (!readSalaries(&salary1, &salary2)) {
            attempts++;
            printf("Invalid input format.\n");
            printf("Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            continue;
        }

        // Call validateSalary for both - if either fails increment
        // attempts, display valid range message, then continue
        if (!validateSalary(salary1) || !validateSalary(salary2)) {
            attempts++;
            printf("Salaries must be between £0 and £1,000,000.\n");
            printf("Attempts remaining: %d\n", MAX_ATTEMPTS - attempts);
            continue;
        }

        // All validations passed
        inputValid = true;
    }

    // Question 4: check if loop exited due to max attempts exceeded
    if (attempts >= MAX_ATTEMPTS && !inputValid) {
        printf("Maximum attempts exceeded. Program terminated.\n");
        return 1;
    }

    // Question 5 Task: call calculateMortgage after successful input
    mortgage = calculateMortgage(salary1, salary2);

    // Question 5 Task: check if result is negative (overflow error)
    if (mortgage < 0) {
        printf("Error: Mortgage calculation failed due to overflow.\n");
        return 1; // return 1 on error
    }

    // Question 5 Task: display success message
    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);
    return 0; // return 0 on success
}

// Secure function to read salaries with NULL pointer check
bool readSalaries(double *salary1, double *salary2) {
    if (salary1 == NULL || salary2 == NULL) {
        return false;
    }
    if (scanf("%lf %lf", salary1, salary2) != 2) {
        while (getchar() != '\n');
        return false;
    }
    return true;
}

// Function to validate salary is within acceptable range
bool validateSalary(double salary) {
    const double MIN_SALARY = 0.0;
    const double MAX_SALARY = 1000000.0;
    if (salary < MIN_SALARY || salary > MAX_SALARY) {
        return false;
    }
    return true;
}

// Secure mortgage calculation with overflow checking
double calculateMortgage(double salary1, double salary2) {
    double larger  = largerSalary(salary1, salary2);
    double smaller = smallerSalary(salary1, salary2);
    double mortgage;

    // Check for potential overflow before multiplication
    if (larger > (LLONG_MAX / 3)) {
        return -1;
    }
    mortgage = larger * 3;

    // Check for potential overflow before addition
    if (mortgage > (LLONG_MAX - smaller)) {
        return -1;
    }
    mortgage += smaller;
    return mortgage;
}

// Function for selecting larger salary
double largerSalary(double salary1, double salary2) {
    if (salary1 > salary2)
        return salary1;
    else
        return salary2;
}

// Function for selecting smaller salary
double smallerSalary(double salary1, double salary2) {
    if (salary1 > salary2)
        return salary2;
    else
        return salary1;
}