
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    
    char street[40];
    char city[30];
    char postalCode[10];
    
}Address;

typedef struct{
    
    int hour, minute, second;
    
}TimeStamp;

typedef struct{
    
    int orderID;
    char customerName[30];
    Address address;
    TimeStamp orderTime;
    TimeStamp deliveryTime;
    char pizzaSize;
    float price;
    
}PizzaOrder;

void swapOrders(PizzaOrder *a, PizzaOrder *b){
    
    PizzaOrder temp;
    
    temp = *a;
    *a = *b;
    *b = temp;
    
}

void printComparison(PizzaOrder *a, PizzaOrder *b){
    
    printf("\nFirst Order\n");
    printf("Name: %s\n", a->customerName);
    printf("Order ID: %d\n", a->orderID);
    printf("City: %s\n", a->address.city);
    printf("Pizza Size: %c\n", a->pizzaSize);
    printf("Price: %f\n", a->price);
    printf("Delivery Time: %d:%d:%d\n",
           a->deliveryTime.hour,
           a->deliveryTime.minute,
           a->deliveryTime.second);
    
    printf("\nSecond Order\n");
    printf("Name: %s\n", b->customerName);
    printf("Order ID: %d\n", b->orderID);
    printf("City: %s\n", b->address.city);
    printf("Pizza Size: %c\n", b->pizzaSize);
    printf("Price: %f\n", b->price);
    printf("Delivery Time: %d:%d:%d\n",
           b->deliveryTime.hour,
           b->deliveryTime.minute,
           b->deliveryTime.second);
    
}

int main(){
    
    PizzaOrder o1, o2;
    PizzaOrder *ptr;
    
    int i, j;
    int sec1, sec2;
    int minutes;
    int valid;
    int highest;
    float difference;
    
    for(i = 0; i < 2; i++){
        
        if(i == 0)
            ptr = &o1;
        else
            ptr = &o2;
        
        printf("\nEnter order ID: ");
        scanf("%d", &ptr->orderID);
        getchar();
        
        printf("Enter customer name: ");
        fgets(ptr->customerName, 30, stdin);
        
        for(j = 0; ptr->customerName[j] != '\0'; j++){
            if(ptr->customerName[j] == '\n')
                ptr->customerName[j] = '\0';
        }
        
        printf("Enter street: ");
        fgets(ptr->address.street, 40, stdin);
        
        for(j = 0; ptr->address.street[j] != '\0'; j++){
            if(ptr->address.street[j] == '\n')
                ptr->address.street[j] = '\0';
        }
        
        printf("Enter city: ");
        fgets(ptr->address.city, 30, stdin);
        
        for(j = 0; ptr->address.city[j] != '\0'; j++){
            if(ptr->address.city[j] == '\n')
                ptr->address.city[j] = '\0';
        }
        
        printf("Enter postal code: ");
        scanf("%s", ptr->address.postalCode);
        
        printf("Enter order hour: ");
        scanf("%d", &ptr->orderTime.hour);
        
        printf("Enter order minute: ");
        scanf("%d", &ptr->orderTime.minute);
        
        printf("Enter order second: ");
        scanf("%d", &ptr->orderTime.second);
        
        printf("Enter pizza size: ");
        scanf(" %c", &ptr->pizzaSize);
        
        printf("Enter price: ");
        scanf("%f", &ptr->price);
        
        getchar();
        
    }
    
    for(i = 0; o1.address.city[i] != '\0' &&
                o2.address.city[i] != '\0'; i++){
        
        if(tolower(o1.address.city[i]) !=
           tolower(o2.address.city[i])){
            break;
        }
        
    }
    
    if(tolower(o1.address.city[i]) <
       tolower(o2.address.city[i])){
        printf("\n%s comes first alphabetically.\n",
               o1.address.city);
    }
    else if(tolower(o1.address.city[i]) >
            tolower(o2.address.city[i])){
        printf("\n%s comes first alphabetically.\n",
               o2.address.city);
    }
    else{
        printf("\nBoth cities are same.\n");
    }
    
    for(i = 0; i < 2; i++){
        
        if(i == 0)
            ptr = &o1;
        else
            ptr = &o2;
        
        valid = 1;
        j = 0;
        
        while(ptr->address.postalCode[j] != '\0'){
            
            if(!isdigit(ptr->address.postalCode[j])){
                valid = 0;
            }
            
            j++;
        }
        
        if(valid == 0){
            printf("\nPostal code of %s is Invalid.\n",
                   ptr->customerName);
        }
        
    }
    
    sec1 = o1.orderTime.hour * 3600 +
           o1.orderTime.minute * 60 +
           o1.orderTime.second;
    
    sec2 = o2.orderTime.hour * 3600 +
           o2.orderTime.minute * 60 +
           o2.orderTime.second;
    
    if(sec1 < sec2){
        printf("\n%s order was placed earlier.\n",
               o1.customerName);
    }
    else if(sec2 < sec1){
        printf("\n%s order was placed earlier.\n",
               o2.customerName);
    }
    else{
        printf("\nBoth orders were placed at the same time.\n");
    }
    
    printf("\nBefore swap:\n");
    printf("%s\n", o1.customerName);
    printf("%s\n", o2.customerName);
    
    swapOrders(&o1, &o2);
    
    printf("\nAfter swap:\n");
    printf("%s\n", o1.customerName);
    printf("%s\n", o2.customerName);
    
    do{
        printf("\nEnter minutes to add from 1 to 120: ");
        scanf("%d", &minutes);
        
    }while(minutes < 1 || minutes > 120);
    
    o1.deliveryTime = o1.orderTime;
    o1.deliveryTime.minute = o1.deliveryTime.minute + minutes;
    
    while(o1.deliveryTime.minute >= 60){
        o1.deliveryTime.minute = o1.deliveryTime.minute - 60;
        o1.deliveryTime.hour++;
    }
    
    if(o1.deliveryTime.hour >= 24){
        o1.deliveryTime.hour = o1.deliveryTime.hour - 24;
        printf("Next day delivery for %s.\n", o1.customerName);
    }
    
    o2.deliveryTime = o2.orderTime;
    o2.deliveryTime.minute = o2.deliveryTime.minute + minutes;
    
    while(o2.deliveryTime.minute >= 60){
        o2.deliveryTime.minute = o2.deliveryTime.minute - 60;
        o2.deliveryTime.hour++;
    }
    
    if(o2.deliveryTime.hour >= 24){
        o2.deliveryTime.hour = o2.deliveryTime.hour - 24;
        printf("Next day delivery for %s.\n", o2.customerName);
    }
    
    printComparison(&o1, &o2);
    
    highest = 0;
    
    for(i = 0; i < 2; i++){
        
        if(i == 0)
            ptr = &o1;
        else
            ptr = &o2;
        
        if(ptr->price > o1.price){
            highest = 1;
        }
        
    }
    
    if(o1.price > o2.price){
        difference = o1.price - o2.price;
        printf("\n%s has the higher price.\n", o1.customerName);
    }
    else if(o2.price > o1.price){
        difference = o2.price - o1.price;
        printf("\n%s has the higher price.\n", o2.customerName);
    }
    else{
        difference = 0;
        printf("\nBoth orders have equal prices.\n");
    }
    
    printf("Price difference: %f\n", difference);
    
    return 0;
}

