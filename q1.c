#include <stdio.h>
#include <stdlib.h>
#include <string.h>

	
	typedef struct{
		
		char customerName[30];
		int cardNumber, cupsBought;
		float totalSpent;
		
	}LoyaltyCard;
	
	void printCard(){
		
		printf("====================\n");
		printf("BREW HAVEN LOYALTY CARD\n");
		printf("====================\n");
		printf("Name    : %s \n");	
		printf("Card #  : %d\n"); 
		printf("Cups    : %d\n");
		printf("Spent   : %.2f\n");
		printf("====================");
					
	}
	
	int main(){
		float avg;
		
		LoyaltyCard c1,c2;
		
	
		  printf("Enter first customer name: ");
fgets(c1.customerName, 30, stdin);

    printf("Enter card number: ");
    scanf("%d", &c1.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c1.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c1.totalSpent);


getchar();
    printf("\nEnter second customer name: ");
  fgets(c2.customerName, 30, stdin);

    printf("Enter card number: ");
    scanf("%d", &c2.cardNumber);

    printf("Enter cups bought: ");
    scanf("%d", &c2.cupsBought);

    printf("Enter total amount spent: ");
    scanf("%f", &c2.totalSpent);
    
     if (c1.cupsBought > c2.cupsBought){
        printf("\n%s bought more cups.", c1.customerName);
    }
    else if (c2.cupsBought > c1.cupsBought){
        printf("\n%s bought more cups.", c2.customerName);
    }
    else{
        printf("\nBoth customers bought equal cups.");
    }
	
	return 0;
}
