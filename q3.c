
#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
    
}Character;

int sameName(char a[], char b[]){
    
    int i;
    
    for(i = 0; a[i] != '\0' && b[i] != '\0'; i++){
        
        if(tolower(a[i]) != tolower(b[i])){
            return 0;
        }
        
    }
    
    if(a[i] == '\0' && b[i] == '\0'){
        return 1;
    }
    
    return 0;
    
}

void printRoster(Character *arr, int n){
    
    int i;
    
    printf("\nFull Roster\n");
    
    for(i = 0; i < n; i++){
        
        printf("\nName: %s\n", arr[i].name);
        printf("Class: %c\n", arr[i].classType);
        printf("Health: %d\n", arr[i].health);
        printf("Attack: %d\n", arr[i].attack);
        printf("Defense: %d\n", arr[i].defense);
        printf("Speed: %d\n", arr[i].speed);
        printf("Power Score: %f\n", arr[i].powerScore);
        
    }
    
}

void printCharacterCard(Character *c){
    
    printf("\nCharacter Card\n");
    printf("Name: %s\n", c->name);
    printf("Class: %c\n", c->classType);
    printf("Health: %d\n", c->health);
    printf("Attack: %d\n", c->attack);
    printf("Defense: %d\n", c->defense);
    printf("Speed: %d\n", c->speed);
    printf("Power Score: %f\n", c->powerScore);
    
}

int main(){
    
    Character characters[100];
    
    int n, i, j;
    int valid;
    int warriors = 0;
    int mages = 0;
    int archers = 0;
    int highest;
    
    printf("Enter number of characters: ");
    scanf("%d", &n);
    getchar();
    
    if(n < 1 || n > 100){
        printf("Invalid number.\n");
        return 0;
    }
    
    for(i = 0; i < n; i++){
        
        printf("\nCharacter %d\n", i + 1);
        
        do{
            
            valid = 1;
            
            printf("Enter name: ");
            fgets(characters[i].name, 30, stdin);
            
            for(j = 0; characters[i].name[j] != '\0'; j++){
                if(characters[i].name[j] == '\n')
                    characters[i].name[j] = '\0';
            }
            
            for(j = 0; j < i; j++){
                
                if(sameName(characters[i].name, characters[j].name)){
                    valid = 0;
                    printf("Name already exists. Enter again.\n");
                    break;
                }
                
            }
            
        }while(valid == 0);
        
        printf("Enter class W, M or A: ");
        scanf(" %c", &characters[i].classType);
        
        while(characters[i].classType != 'W' &&
              characters[i].classType != 'M' &&
              characters[i].classType != 'A'){
            
            printf("Enter W, M or A: ");
            scanf(" %c", &characters[i].classType);
            
        }
        
        printf("Enter health: ");
        scanf("%d", &characters[i].health);
        
        while(characters[i].health < 100 ||
              characters[i].health > 1000){
            
            printf("Enter health from 100 to 1000: ");
            scanf("%d", &characters[i].health);
            
        }
        
        printf("Enter attack: ");
        scanf("%d", &characters[i].attack);
        
        while(characters[i].attack < 10 ||
              characters[i].attack > 100){
            
            printf("Enter attack from 10 to 100: ");
            scanf("%d", &characters[i].attack);
            
        }
        
        printf("Enter defense: ");
        scanf("%d", &characters[i].defense);
        
        while(characters[i].defense < 10 ||
              characters[i].defense > 100){
            
            printf("Enter defense from 10 to 100: ");
            scanf("%d", &characters[i].defense);
            
        }
        
        printf("Enter speed: ");
        scanf("%d", &characters[i].speed);
        
        while(characters[i].speed < 10 ||
              characters[i].speed > 100){
            
            printf("Enter speed from 10 to 100: ");
            scanf("%d", &characters[i].speed);
            
        }
        
        getchar();
        
    }
    
    for(i = 0; i < n; i++){
        
        characters[i].powerScore =
            (characters[i].health * 0.3) +
            (characters[i].attack * 0.3) +
            (characters[i].defense * 0.2) +
            (characters[i].speed * 0.2);
        
    }
    
    highest = 0;
    i = 1;
    
    while(i < n){
        
        if(characters[i].powerScore >
           characters[highest].powerScore){
            highest = i;
        }
        
        i++;
        
    }
    
    printf("\nHighest Power Character: %s\n",
           characters[highest].name);
    printf("Power Score: %f\n",
           characters[highest].powerScore);
    
    for(i = 0; i < n; i++){
        
        if(characters[i].classType == 'W'){
            warriors++;
        }
        else if(characters[i].classType == 'M'){
            mages++;
        }
        else{
            archers++;
        }
        
    }
    
    printf("\nWarriors: %d\n", warriors);
    printf("Mages: %d\n", mages);
    printf("Archers: %d\n", archers);
    
    for(i = 0; i < n; i++){
        
        if(characters[i].powerScore > 700 &&
           characters[i].attack > 80){
            
            printf("Overpowered character: %s\n",
                   characters[i].name);
            
        }
        
    }
    
    printRoster(characters, n);
    
    printCharacterCard(&characters[highest]);
    
    return 0;
}

