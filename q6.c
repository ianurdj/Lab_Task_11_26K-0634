
#include <stdio.h>
#include <stdlib.h>

typedef struct{
    
    int hour;
    int minute;
    float temperature;
    
}Reading;

int main(){
    
    Reading *readings;
    Reading temp;
    
    int n, i, j;
    int choice;
    int valid;
    int highCount = 0;
    int lowCount = 0;
    int highest = 0;
    int lowest = 0;
    int longest = 0;
    int current = 0;
    int position;
    
    float highThreshold, lowThreshold;
    float total = 0;
    float average, range;
    
    printf("Enter number of readings: ");
    scanf("%d", &n);
    
    printf("Enter high alert threshold: ");
    scanf("%f", &highThreshold);
    
    printf("Enter low alert threshold: ");
    scanf("%f", &lowThreshold);
    
    if(n < 1){
        printf("Invalid number of readings.\n");
        return 0;
    }
    
    readings = malloc(n * sizeof(Reading));
    
    if(readings == NULL){
        printf("Memory not allocated.\n");
        return 0;
    }
    
    for(i = 0; i < n; i++){
        
        printf("\nEnter hour: ");
        scanf("%d", &readings[i].hour);
        
        while(readings[i].hour < 0 || readings[i].hour > 23){
            printf("Enter hour from 0 to 23: ");
            scanf("%d", &readings[i].hour);
        }
        
        printf("Enter minute: ");
        scanf("%d", &readings[i].minute);
        
        while(readings[i].minute < 0 || readings[i].minute > 59){
            printf("Enter minute from 0 to 59: ");
            scanf("%d", &readings[i].minute);
        }
        
        if(i > 0){
            
            while(readings[i].hour * 60 + readings[i].minute <
                  readings[i - 1].hour * 60 + readings[i - 1].minute){
                
                printf("Time is earlier than previous reading.\n");
                
                printf("Enter hour: ");
                scanf("%d", &readings[i].hour);
                
                printf("Enter minute: ");
                scanf("%d", &readings[i].minute);
                
            }
            
        }
        
        printf("Enter temperature: ");
        scanf("%f", &readings[i].temperature);
        
    }
    
    do{
        
        printf("\n1. Add reading\n");
        printf("2. Delete reading\n");
        printf("3. Display summary\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        if(choice == 1){
            
            readings = realloc(readings, (n + 1) * sizeof(Reading));
            
            if(readings == NULL){
                printf("Memory not allocated.\n");
                return 0;
            }
            
            do{
                
                valid = 1;
                
                printf("Enter hour: ");
                scanf("%d", &readings[n].hour);
                
                printf("Enter minute: ");
                scanf("%d", &readings[n].minute);
                
                if(readings[n].hour < 0 || readings[n].hour > 23 ||
                   readings[n].minute < 0 || readings[n].minute > 59){
                    valid = 0;
                    printf("Invalid time.\n");
                }
                
                if(n > 0){
                    
                    if(readings[n].hour * 60 + readings[n].minute <
                       readings[n - 1].hour * 60 + readings[n - 1].minute){
                        
                        valid = 0;
                        printf("Time must not be earlier than previous reading.\n");
                        
                    }
                    
                }
                
            }while(valid == 0);
            
            printf("Enter temperature: ");
            scanf("%f", &readings[n].temperature);
            
            n++;
            
        }
        else if(choice == 2){
            
            printf("Enter reading number to delete: ");
            scanf("%d", &position);
            
            if(position < 1 || position > n){
                printf("Invalid reading number.\n");
            }
            else{
                
                for(i = position - 1; i < n - 1; i++){
                    readings[i] = readings[i + 1];
                }
                
                n--;
                
                readings = realloc(readings, n * sizeof(Reading));
                
                printf("Reading deleted.\n");
                
            }
            
        }
        else if(choice == 3){
            
            if(n == 0){
                printf("No readings available.\n");
            }
            else{
                
                highest = 0;
                lowest = 0;
                total = 0;
                highCount = 0;
                lowCount = 0;
                longest = 0;
                current = 0;
                
                for(i = 0; i < n; i++){
                    
                    total = total + readings[i].temperature;
                    
                    if(readings[i].temperature >
                       readings[highest].temperature){
                        highest = i;
                    }
                    
                    if(readings[i].temperature <
                       readings[lowest].temperature){
                        lowest = i;
                    }
                    
                    if(readings[i].temperature > highThreshold){
                        highCount++;
                        current++;
                        
                        if(current > longest){
                            longest = current;
                        }
                    }
                    else{
                        current = 0;
                    }
                    
                    if(readings[i].temperature < lowThreshold){
                        lowCount++;
                    }
                    
                }
                
                average = total / n;
                range = readings[highest].temperature -
                        readings[lowest].temperature;
                
                printf("\nAll Readings\n");
                
                for(i = 0; i < n; i++){
                    
                    printf("%d:%d  %f\n",
                           readings[i].hour,
                           readings[i].minute,
                           readings[i].temperature);
                    
                }
                
                printf("\nHighest temperature: %f\n",
                       readings[highest].temperature);
                printf("Time: %d:%d\n",
                       readings[highest].hour,
                       readings[highest].minute);
                
                printf("\nLowest temperature: %f\n",
                       readings[lowest].temperature);
                printf("Time: %d:%d\n",
                       readings[lowest].hour,
                       readings[lowest].minute);
                
                printf("\nHigh alerts: %d\n", highCount);
                printf("Low alerts: %d\n", lowCount);
                printf("Average temperature: %f\n", average);
                printf("Temperature range: %f\n", range);
                
                printf("\nSudden temperature changes:\n");
                
                for(i = 1; i < n; i++){
                    
                    if(readings[i].temperature -
                       readings[i - 1].temperature > 5 ||
                       readings[i - 1].temperature -
                       readings[i].temperature > 5){
                        
                        printf("Between reading %d and %d\n", i, i + 1);
                        
                    }
                    
                }
                
                printf("\nLongest continuous high alert: %d readings\n",
                       longest);
                
            }
            
        }
        
    }while(choice != 0);
    
    free(readings);
    
    return 0;
}

