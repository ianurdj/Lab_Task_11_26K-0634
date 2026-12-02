
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
    
}Device;

void toggleDevice(Device *d){
    
    if(d->isOn == 1){
        d->isOn = 0;
        d->level = 0;
    }
    else{
        d->isOn = 1;
        d->level = 3;
    }
    
}

void setLevel(Device *d, int newLevel){
    
    if(newLevel < 0 || newLevel > 5){
        printf("Invalid level.\n");
    }
    else if(d->isOn == 0){
        printf("Turn device ON first.\n");
    }
    else{
        d->level = newLevel;
    }
    
}

float calculatePowerUsage(Device *d, float hours){
    
    if(d->isOn == 1){
        return d->powerRating * hours * (d->level / 5.0);
    }
    else{
        return 0;
    }
    
}

void updateHours(Device *d, float hours){
    
    if(d->isOn == 1){
        d->hoursUsed = d->hoursUsed + hours;
    }
    
}

void printDeviceStatus(Device *d){
    
    printf("\n%s [", d->deviceName);
    
    if(d->deviceType == 'L')
        printf("Light");
    else if(d->deviceType == 'F')
        printf("Fan");
    else
        printf("AC");
    
    printf("] : ");
    
    if(d->isOn == 1)
        printf("ON");
    else
        printf("OFF");
    
    printf(" (Level %d) : %.2fW : %.2f hrs\n",
           d->level, d->powerRating, d->hoursUsed);
    
}

void masterOff(Device *devices, int n){
    
    Device *ptr;
    
    for(ptr = devices; ptr < devices + n; ptr++){
        ptr->isOn = 0;
        ptr->level = 0;
    }
    
}

int main(){
    
    Device devices[100];
    Device *ptr;
    
    int n, i;
    int onCount = 0;
    int highestHours = 0;
    int highestPower = 0;
    
    float totalPower = 0;
    float usage;
    float totalCost;
    
    printf("Enter number of devices: ");
    scanf("%d", &n);
    
    if(n < 1 || n > 100){
        printf("Invalid number of devices.\n");
        return 0;
    }
    
    for(i = 0; i < n; i++){
        
        printf("\nEnter device name: ");
        scanf("%29s", devices[i].deviceName);
        
        printf("Enter type L for Light, F for Fan, C for AC: ");
        scanf(" %c", &devices[i].deviceType);
        
        while(devices[i].deviceType != 'L' &&
              devices[i].deviceType != 'F' &&
              devices[i].deviceType != 'C'){
            
            printf("Enter L, F or C: ");
            scanf(" %c", &devices[i].deviceType);
        }
        
        printf("Enter power rating: ");
        scanf("%f", &devices[i].powerRating);
        
        printf("Enter state 1 for ON, 0 for OFF: ");
        scanf("%d", &devices[i].isOn);
        
        while(devices[i].isOn != 0 && devices[i].isOn != 1){
            printf("Enter 1 or 0: ");
            scanf("%d", &devices[i].isOn);
        }
        
        printf("Enter level 0 to 5: ");
        scanf("%d", &devices[i].level);
        
        while(devices[i].level < 0 || devices[i].level > 5){
            printf("Enter level 0 to 5: ");
            scanf("%d", &devices[i].level);
        }
        
        if(devices[i].isOn == 0){
            devices[i].level = 0;
        }
        
        printf("Enter hours used today: ");
        scanf("%f", &devices[i].hoursUsed);
        
        while(devices[i].hoursUsed < 0){
            printf("Enter valid hours: ");
            scanf("%f", &devices[i].hoursUsed);
        }
        
    }
    
    for(ptr = devices; ptr < devices + n; ptr++){
        
        if(ptr->isOn == 1){
            onCount++;
        }
        
        usage = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalPower = totalPower + usage;
        
        if(usage > calculatePowerUsage(&devices[highestPower],
                                       devices[highestPower].hoursUsed)){
            highestPower = ptr - devices;
        }
        
        if(ptr->hoursUsed > devices[highestHours].hoursUsed){
            highestHours = ptr - devices;
        }
        
    }
    
    printf("\nDevices ON: %d\n", onCount);
    
    printf("\nDevice using the most power: %s\n",
           devices[highestPower].deviceName);
    
    printf("Power usage: %.2f Wh\n",calculatePowerUsage(&devices[highestPower],devices[highestPower].hoursUsed));
    
    printf("\nTotal power consumption: %.2f Wh\n", totalPower);
    
    for(ptr = devices; ptr < devices + n; ptr++){
        printDeviceStatus(ptr);
    }
    
    printf("\nDevice with highest hours: %s\n",
           devices[highestHours].deviceName);
    
    if(devices[highestHours].hoursUsed > 8){
        printf("Warning: Device used for more than 8 hours.\n");
    }
    
    totalCost = (totalPower / 1000) * 15;
    
    printf("\nTotal daily energy cost: Rs. %.2f\n", totalCost);
    
    masterOff(devices, n);
    
    printf("\nAll devices turned OFF.\n");
    
    return 0;
}

