#include <stdio.h>


double calculateRepayment(double loan, double interestRate, int years, int currentYear) {
    
    if (loan <= 0) {
        printf("Year %d: Loan fully repaid!\n", currentYear);
        return 0;
    }
    
    
    if (years == 0) {
        printf("Year %d: Remaining loan = %.2f (Term completed)\n", currentYear, loan);
        return loan; 
    }
    
   
    double interest = loan * (interestRate / 100);
    loan += interest; 
    
   
    double installment = loan / years;
    
    
    loan -= installment;
    
    
    if (loan < 0) {
        installment += loan; 
        loan = 0;
    }
    
    
    printf("Year %d: Remaining loan = %.2f, Interest = %.2f, Installment = %.2f\n", 
           currentYear, loan, interest, installment);
    
    
    return installment + calculateRepayment(loan, interestRate, years - 1, currentYear + 1);
}


double calculateTotalRepayment(double loan, double interestRate, int years) {
    printf("\n Loan Repayment Schedule: \n");
    printf("Initial Loan: %.2f\n", loan);
    printf("Interest Rate: %.2f%%\n", interestRate);
    printf("Term: %d years\n\n", years);
    
    double total = calculateRepayment(loan, interestRate, years, 1);
    
    printf("\nTotal Repayment Amount: %.2f\n", total);
    return total;
}


double calculateRepaymentWithExtra(double loan, double interestRate, int years, 
                                   int currentYear, double extraPayment) {
   
    if (loan <= 0) {
        printf("Year %d: Loan fully repaid!\n", currentYear);
        return 0;
    }
    
    
    if (years == 0) {
        printf("Year %d: Remaining loan = %.2f (Term completed)\n", currentYear, loan);
        return loan;
    }
    

    double interest = loan * (interestRate / 100);
    loan += interest;
    

    double installment = loan / years;
    
    
    double totalPayment = installment + extraPayment;
    
   
    loan -= totalPayment;
    
   
    if (loan < 0) {
        totalPayment += loan; 
        loan = 0;
    }
    
    printf("Year %d: Remaining loan = %.2f, Interest = %.2f, Payment = %.2f (Installment: %.2f + Extra: %.2f)\n", 
           currentYear, loan, interest, totalPayment, installment, extraPayment);
    
    
    return totalPayment + calculateRepaymentWithExtra(loan, interestRate, years - 1, 
                                                     currentYear + 1, extraPayment);
}

int main() {
    
    printf(" Loan of 100,000 at 5%% interest for 3 years: \n");
    calculateTotalRepayment(100000, 5, 3);
    
    printf("\n\nExtended  with Extra Payments: \n");
    printf("Loan: 100,000 at 5%% interest for 3 years with 5,000 extra payment yearly\n");
    
    double loan = 100000;
    double interestRate = 5;
    int years = 3;
    double extraPayment = 5000;
    
    printf("\nInitial Loan: %.2f\n", loan);
    printf("Interest Rate: %.2f%%\n", interestRate);
    printf("Term: %d years\n", years);
    printf("Extra Yearly Payment: %.2f\n\n", extraPayment);
    
    double total = calculateRepaymentWithExtra(loan, interestRate, years, 1, extraPayment);
    printf("\nTotal Repayment Amount: %.2f\n", total);
    
    return 0;
}
