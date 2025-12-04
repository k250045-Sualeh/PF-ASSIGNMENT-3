#include <stdio.h>

double calculateRepayment(double loan, double interestRate, int years, int currentYear, double installment) {
    if (loan <= 0 || years == 0) {  // Base case
        if (loan < 0) loan = 0;
        printf("Year %d: Remaining loan = %.2f\n", currentYear - 1, loan);
        return 0;
    }
    loan = loan * (1 + interestRate);

    // Subtract fixed installment
    loan -= installment;
    if (loan < 0) loan = 0;

    printf("Year %d: Remaining loan = %.2f\n", currentYear, loan);

    // Recursive call 
    return installment + calculateRepayment(loan, interestRate, years - 1, currentYear + 1, installment);
}

int main() {
    double loan = 100000;
    double rate = 0.05;       // 5% interest
    int years = 3;
    double installment = 35000; // fixed yearly payment

    printf("Scheduled Loan Payment:\n");
    double total = calculateRepayment(loan, rate, years, 1, installment);

    printf("Total repayment over %d years: %.2f\n", years, total);
    return 0;
}
