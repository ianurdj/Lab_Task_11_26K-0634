
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct{
    
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
    
}Seat;

int isValidRoll(const char *roll){
    
    int i, length;
    
    length = strlen(roll);
    
    if(length < 6 || length > 12){
        return 0;
    }
    
    for(i = 0; roll[i] != '\0'; i++){
        if(!isalnum((unsigned char)roll[i])){
            return 0;
        }
    }
    
    return 1;
    
}

int sameRoll(char a[], char b[]){
    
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

void makeSeats(Seat *students, int n, int capacity){
    
    int i;
    
    for(i = 0; i < n; i++){
        
        students[i].hallNumber = i / capacity + 1;
        
        sprintf(students[i].seatNumber, "H%d-S%d",
                students[i].hallNumber, i % capacity + 1);
        
    }
    
}

int main(){
    
    Seat *students;
    Seat temp;
    
    int n, capacity;
    int i, j, choice;
    int valid, found;
    int position;
    char name[100];
    char roll[15];
    
    printf("Enter number of students: ");
    scanf("%d", &n);
    
    printf("Enter hall capacity: ");
    scanf("%d", &capacity);
    
    if(n < 1 || capacity < 1){
        printf("Invalid input.\n");
        return 0;
    }
    
    students = malloc(n * sizeof(Seat));
    
    if(students == NULL){
        printf("Memory not allocated.\n");
        return 0;
    }
    
    for(i = 0; i < n; i++){
        
        getchar();
        
        printf("\nEnter student name: ");
        fgets(name, 100, stdin);
        name[strcspn(name, "\n")] = '\0';
        
        students[i].studentName = malloc(strlen(name) + 1);
        
        if(students[i].studentName == NULL){
            printf("Memory not allocated.\n");
            return 0;
        }
        
        strcpy(students[i].studentName, name);
        
        do{
            
            valid = 1;
            
            printf("Enter roll number: ");
            scanf("%s", roll);
            
            if(isValidRoll(roll) == 0){
                valid = 0;
                printf("Invalid roll number.\n");
            }
            
            for(j = 0; j < i; j++){
                if(sameRoll(roll, students[j].rollNumber)){
                    valid = 0;
                    printf("Roll number already exists.\n");
                    break;
                }
            }
            
        }while(valid == 0);
        
        strcpy(students[i].rollNumber, roll);
        
    }
    
    for(i = 0; i < n; i++){
        for(j = i + 1; j < n; j++){
            
            if(strcmp(students[i].rollNumber,
                      students[j].rollNumber) > 0){
                
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
                
            }
            
        }
    }
    
    makeSeats(students, n, capacity);
    
    do{
        
        printf("\n1. Add student\n");
        printf("2. Remove student\n");
        printf("3. Search student\n");
        printf("4. Display seating plan\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        if(choice == 1){
            
            students = realloc(students, (n + 1) * sizeof(Seat));
            
            if(students == NULL){
                printf("Memory not allocated.\n");
                return 0;
            }
            
            getchar();
            
            printf("Enter student name: ");
            fgets(name, 100, stdin);
            name[strcspn(name, "\n")] = '\0';
            
            students[n].studentName = malloc(strlen(name) + 1);
            strcpy(students[n].studentName, name);
            
            do{
                
                valid = 1;
                
                printf("Enter roll number: ");
                scanf("%s", roll);
                
                if(isValidRoll(roll) == 0){
                    valid = 0;
                    printf("Invalid roll number.\n");
                }
                
                for(i = 0; i < n; i++){
                    if(sameRoll(roll, students[i].rollNumber)){
                        valid = 0;
                        printf("Roll number already exists.\n");
                        break;
                    }
                }
                
            }while(valid == 0);
            
            strcpy(students[n].rollNumber, roll);
            n++;
            
            for(i = 0; i < n; i++){
                for(j = i + 1; j < n; j++){
                    
                    if(strcmp(students[i].rollNumber,
                              students[j].rollNumber) > 0){
                        
                        temp = students[i];
                        students[i] = students[j];
                        students[j] = temp;
                        
                    }
                    
                }
            }
            
            makeSeats(students, n, capacity);
            
        }
        else if(choice == 2){
            
            printf("Enter roll number to remove: ");
            scanf("%s", roll);
            
            found = 0;
            
            for(i = 0; i < n; i++){
                
                if(sameRoll(roll, students[i].rollNumber)){
                    
                    free(students[i].studentName);
                    
                    for(j = i; j < n - 1; j++){
                        students[j] = students[j + 1];
                    }
                    
                    n--;
                    found = 1;
                    break;
                    
                }
                
            }
            
            if(found == 1){
                
                students = realloc(students, n * sizeof(Seat));
                makeSeats(students, n, capacity);
                printf("Student removed.\n");
                
            }
            else{
                printf("Student not found.\n");
            }
            
        }
        else if(choice == 3){
            
            printf("Enter roll number to search: ");
            scanf("%s", roll);
            
            found = 0;
            
            for(i = 0; i < n; i++){
                
                if(sameRoll(roll, students[i].rollNumber)){
                    
                    printf("Name: %s\n", students[i].studentName);
                    printf("Roll Number: %s\n", students[i].rollNumber);
                    printf("Seat: %s\n", students[i].seatNumber);
                    
                    found = 1;
                    break;
                    
                }
                
            }
            
            if(found == 0){
                printf("Student not found.\n");
            }
            
        }
        else if(choice == 4){
            
            makeSeats(students, n, capacity);
            
            for(i = 0; i < n; i++){
                
                if(i == 0 || students[i].hallNumber != students[i - 1].hallNumber){
                    printf("\nHall %d\n", students[i].hallNumber);
                }
                
                printf("%s  %s  %s\n",
                       students[i].studentName,
                       students[i].rollNumber,
                       students[i].seatNumber);
                
            }
            
        }
        
    }while(choice != 0);
    
    for(i = 0; i < n; i++){
        free(students[i].studentName);
    }
    
    free(students);
    
    return 0;
}

