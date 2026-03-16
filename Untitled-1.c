/* CalculateMortgageSecure.c
Practical 4, Part 2 (a1)
Anshika Upadhyay

Question 1: Input Validation
- If the user enters letters (e.g. "abc def"): scanf fails to read the values,
  salary1 and salary2 are left uninitialised, causing unpredictable/garbage output.
- If only one salary is entered: scanf only reads one value, the second salary
  is uninitialised, causing garbage output or the program hangs waiting for input.
- If negative salaries are entered: scanf accepts them without error, and the
  program calculates a negative or incorrect mortgage with no warning to the user.

Question 2: scanf Return Values
- scanf returns the NUMBER of items successfully read.
  e.g. scanf(" %lf %lf", &salary1, &salary2) returns 2 if both values are read.
- scanf returns 0 if input was found but didn't match the expected format.
  e.g. user typed "abc" when a number was expected.
- scanf returns EOF (-1) if the input stream ends unexpectedly.
  e.g. user presses Ctrl+Z on Windows.
- To validate: compare the return value to the number of variables expected:
  if (scanf(" %lf %lf", &salary1, &salary2) != 2) { handle error }

Question 4: Creating a Validation Function
- What should readSalaries do?
  It should handle all input reading and validation in one place,
  separate from main. It reads two salaries from the user, validates
  them, and retries up to MAX_ATTEMPTS times if input is invalid.

- What parameters should it accept?
  It should accept two pointers to double variables:
  double *salary1, double *salary2
  Pointers are used so the function can modify the original variables
  in main directly, since C passes by value by default.
  e.g. bool readSalaries(double *salary1, double *salary2)

- What should it return to indicate success or failure?
  It should return a bool:
  - return true if salaries were read and validated successfully
  - return false if all attempts failed
  if (readSalaries(&salary1, &salary2) == false) { handle error }

- What defensive check should you perform before using pointers?
  Always check that the pointers are not NULL before dereferencing them.
  Dereferencing a NULL pointer causes a crash (undefined behaviour).
  if (salary1 == NULL || salary2 == NULL) {
      printf("Error: NULL pointer passed to readSalaries.\n");
      return false;
  }

Question 5: Range Validation
- What is a reasonable minimum salary?
  0.0 - a salary cannot be negative as you cannot earn less than nothing.
  A salary of 0.0 represents the lowest possible valid salary.

- What is a reasonable maximum salary?
  £1,000,000 - anything above this is unrealistic for a standard
  mortgage calculation and is likely a data entry error.

- Why is it important to set upper limits on input values?
  1. Prevents overflow - extremely large numbers can cause the program
     to behave unexpectedly or crash.
  2. Prevents unrealistic results - a salary of 999999999999 would
     produce a meaningless mortgage figure.
  3. Security - without upper limits, attackers can deliberately enter
     huge values to cause overflow vulnerabilities or crash the program.
  4. Data integrity - ensures only meaningful, realistic data
     is processed by the program.

Question 6: Overflow Protection
- What is LLONG_MAX?
  LLONG_MAX is the maximum value a long long integer can hold,
  defined in limits.h. Its value is 9,223,372,036,854,775,807.
  If a calculation exceeds this value, overflow occurs and the result
  wraps around to a negative number, causing incorrect output.

- Before multiplying larger salary by 3, how can you check for overflow?
  Divide LLONG_MAX by 3 and check if the salary exceeds that result.
  If larger > (LLONG_MAX / 3) then multiplying by 3 would overflow.
  e.g.
  if (larger > (LLONG_MAX / 3)) {
      printf("Error: Salary too large, overflow would occur.\n");
      return -1.0;
  }

- How can you indicate an error in calculateMortgage function?
  Return a special sentinel value that cannot be a valid mortgage result.
  Since mortgages cannot be negative, returning -1.0 signals an error.
  The caller (main) can then check:
  if (mortgage < 0) {
      printf("Error: Mortgage calculation failed.\n");
      return 1;
  }

Question 7: Error Handling in Main
- What should happen if readSalaries fails?
  If readSalaries returns false, it means the user failed to enter valid
  salaries after MAX_ATTEMPTS tries. Main should print a clear error
  message and return 1 to indicate the program exited with an error.
  e.g.
  if (readSalaries(&salary1, &salary2) == false) {
      printf("Error: Failed to enter valid salaries.\n");
      return 1;
  }

- What should happen if validateSalary fails?
  If validateSalary returns false, the salary is outside the acceptable
  range. Main should print an error message and return 1.
  e.g.
  if (!validateSalary(salary1) || !validateSalary(salary2)) {
      printf("Error: One or both salaries are out of valid range.\n");
      return 1;
  }

- What should happen if calculateMortgage returns -1?
  If calculateMortgage returns -1, an overflow would have occurred
  during the calculation. Main should print a clear error message
  and return 1 to indicate the program exited with an error.
  e.g.
  if (mortgage < 0) {
      printf("Error: Mortgage calculation failed due to overflow.\n");
      return 1;
  }
*/

/* CalculateMortgageSecure.c
   Practical 4, Part 2 (a)
   Secure mortgage calculation with input validation
   @author your name */

#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

// Function declarations
double largerSalary(double salary1, double salary2);
double smallerSalary(double salary1, double salary2);
bool validateSalary(double salary);
bool readSalaries(double *salary1, double *salary2);
double calculateMortgage(double salary1, double salary2);

int main() {
    double salary1, salary2, mortgage;

    printf("Enter two salaries separated by a space:\n");

    if (!readSalaries(&salary1, &salary2)) {
        printf("Error: Invalid input. Program terminated.\n");
        return 1;
    }

    if (!validateSalary(salary1) || !validateSalary(salary2)) {
        printf("Error: Salaries must be positive and within valid range.\n");
        return 1;
    }

    mortgage = calculateMortgage(salary1, salary2);

    if (mortgage < 0) {
        printf("Error: Mortgage calculation failed.\n");
        return 1;
    }

    printf("The maximum size of mortgage is: £ %.2lf\n", mortgage);
    return 0;
}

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

bool validateSalary(double salary) {
    const double MIN_SALARY = 0.0;
    const double MAX_SALARY = 1000000.0;
    if (salary < MIN_SALARY || salary > MAX_SALARY) {
        return false;
    }
    return true;
}

double calculateMortgage(double salary1, double salary2) {
    double larger  = largerSalary(salary1, salary2);
    double smaller = smallerSalary(salary1, salary2);
    double mortgage;
    if (larger > (LLONG_MAX / 3)) {
        return -1;
    }
    mortgage = larger * 3;
    if (mortgage > (LLONG_MAX - smaller)) {
        return -1;
    }
    mortgage += smaller;
    return mortgage;
}

double largerSalary(double salary1, double salary2) {
    if (salary1 > salary2)
        return salary1;
    else
        return salary2;
}

double smallerSalary(double salary1, double salary2) {
    if (salary1 > salary2)
        return salary2;
    else
        return salary1;
}