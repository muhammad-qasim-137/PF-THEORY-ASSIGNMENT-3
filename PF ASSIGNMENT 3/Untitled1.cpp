#include <stdio.h>

float calculateRepayment(float loan, float rate, int years) {

    if (loan <= 0 || years == 0){return 0;}

    float interest = loan * rate;
    loan = loan + interest;

    float installment = 40000;   
    if (installment > loan){installment = loan;}

    loan = loan - installment;

    printf("year #%d: remaining loan = %f\n", years, loan);

    return (installment + calculateRepayment(loan, rate, years - 1));
}

int main() {
	int year;
	float rate,loan;
	printf("ENTER NUMBER OF YEARS:	\n");
	scanf("%d",&year);
	printf("ENTER AMOUNT OF LOAN:	\n");
	scanf("%f",&loan);
	printf("ENTER RATE OF INTEREST:	\n");
	scanf("%f",&rate);
	
    printf("\ntotal repayment = %.2f\n", calculateRepayment(loan, rate, year));
    return 0;
}
