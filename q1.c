#include <stdio.h>
#include <stdlib.h>
#include <string.h>

	
	typedef struct{
		
		char customerName[30];
		int cardNumber, cupsBought;
		float totalSpent;
		
	}LoyaltyCard;
	
	void printCard(LoyaltyCard c){
		
		printf("\n====================\n");
		printf("BREW HAVEN LOYALTY CARD\n");
		printf("====================\n");
		printf("Name    : %s \n", c.customerName);	
		printf("Card #  : %d\n",c.cardNumber); 
		printf("Cups    : %d\n",c.cupsBought);
		printf("Spent   : %.2f\n",c.totalSpent);
		printf("====================");
					
	}
	
	void addCups(LoyaltyCard *c, int cups, float pricePerCup){
    c-> cupsBought = c-> cupsBought + cups;
    c-> totalSpent = c-> totalSpent + cups * pricePerCup;
}
	
	int main(){
	
		 LoyaltyCard c1, c2;
    int extra1, extra2;
    float price1, price2;
    float avg1, avg2;

    int bonus, temp;

    char tier1[20], tier2[20];
	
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
    
    
    printCard(c1);
    printCard(c2);

    if (c1.cupsBought > 0){
        avg1 = c1.totalSpent / c1.cupsBought;
        printf("\nAverage spent by %s: Rs %.2f\n", c1.customerName, avg1);
    }
    else{
        printf("\nNo cups bought by %s.\n", c1.customerName);
    }


    if (c2.cupsBought > 0){
        avg2 = c2.totalSpent / c2.cupsBought;
        printf("Average spent by %s: Rs %.2f\n",c2.customerName, avg2);
    }
    else{
        printf("No cups bought by %s.\n", c2.customerName);
    }


    printf("\nAdditional cups for %s: ", c1.customerName);
    scanf("%d", &extra1);

    printf("Price per cup: ");
    scanf("%f", &price1);

    addCups(&c1, extra1, price1);


    printf("\nAdditional cups for %s: ", c2.customerName);
    scanf("%d", &extra2);

    printf("Price per cup: ");
    scanf("%f", &price2);

    addCups(&c2, extra2, price2);


    switch (c1.cupsBought / 10)
    {
        case 0:
            strcpy(tier1, "Bronze");
            break;

        case 1:
            strcpy(tier1, "Silver");
            break;

        case 2:
            if (c1.cupsBought >= 25)
                strcpy(tier1, "Gold");
            else
                strcpy(tier1, "Silver");
            break;

        case 3:
        case 4:
            strcpy(tier1, "Gold");
            break;

        default:
            strcpy(tier1, "Platinum");
    }


    switch (c2.cupsBought / 10)
    {
        case 0:
            strcpy(tier2, "Bronze");
            break;

        case 1:
            strcpy(tier2, "Silver");
            break;

        case 2:
            if (c2.cupsBought >= 25)
                strcpy(tier2, "Gold");
            else
                strcpy(tier2, "Silver");
            break;

        case 3:
        case 4:
            strcpy(tier2, "Gold");
            break;

        default:
            strcpy(tier2, "Platinum");
    }


    printf("\n%s Tier: %s\n", c1.customerName, tier1);
    printf("%s Tier: %s\n", c2.customerName, tier2);


    bonus = 0;
    temp = c1.cupsBought;


    while (temp >= 10){
        temp = temp - 10;
        bonus++;
    }

    c1.cupsBought = c1.cupsBought + bonus;

  {
  bonus = 0;
    temp = c2.cupsBought;

    while (temp >= 10){
        temp = temp - 10;
        bonus++;
    }

    c2.cupsBought = c2.cupsBought + bonus;
}

    printf("\nCards after bonus update:\n");

    printCard(c1);
    printCard(c2);


    return 0;
}

