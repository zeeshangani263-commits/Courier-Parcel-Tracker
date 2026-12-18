#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define BASE_CHARGE  150
#define MAX 100
#define CHARGE_PER_KILO  50

char globalTrackingCode[MAX][20];
char globalSender[MAX][31];
char globalDistrict[MAX][31];
int globalWeight[MAX];
int globalStatus[MAX];
double globalCharge[MAX];
int globalMonth[MAX];

int recordcount = 0;

void searchParcel(char *code, int *pos, int *found){

    *found = 0;
    *pos = -1;
    for(int i =0; i < recordcount; i++){
        if(strcmp(globalTrackingCode[i], code) == 0){
            *found = 1;
            *pos = i;
            return;
        }
    }
}
void clear_newline(char *str) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

const char* getStatusString(int status)
{

    switch(status) {
        case 0: return "Booked";
        case 1: return "In Transit";
        case 2: return "Delivered";
        case 3: return "Returned";
        default: return "Unknown";
    }
}

void print_banner(void)
{
    printf("**********************************************\n");
    printf("+----Welcome to Courier Parcel Tracker------+\n");
    printf("**********************************************\n\n");

}

void print_menu()
{
    int choice;
    printf("+-------------MENU------------------+\n");
    printf("\t1. Book a Parcel\n");
    printf("\t2. Update Status\n");
    printf("\t3. Track by code\n");
    printf("\t4. Parcels by district\n");
    printf("\t5. Revenue report\n");
    printf("\t6. View all records\n");
    printf("\t0. Save & Exit\n");
    printf("Enter choice: ");
    
}

void inputParcelData(){

    if(recordcount >= MAX){
        printf("\nDatabase full.\n");
        return;
    }

    char buffer[50];
    char tempCode[20];
    int pos, found;

    printf("\n***Enter Parcel Details **\n");
    printf("Enter tracking code: ");
    scanf("%19s", tempCode);

    searchParcel(tempCode, &pos, &found);
    if(found){
        printf("Error: Tracking code already exists.\n");
        return;
    }

    strcpy(globalTrackingCode[recordcount], tempCode);

    while(getchar() != '\n');

    printf("Enter sender name: ");
    fgets(globalSender[recordcount], 31, stdin);
    clear_newline(globalSender[recordcount]);

    printf("Enter destination district: ");
    fgets(globalDistrict[recordcount], 31, stdin);
    clear_newline(globalDistrict[recordcount]);

    
    
    printf("Enter weight in grams: ");
    fgets(buffer, sizeof(buffer), stdin);

    while(sscanf(buffer, "%d", &globalWeight[recordcount]) != 1 || globalWeight[recordcount] <= 0){
        printf("Invalid Input. Weight must be a whole number.\n");
        printf("Enter weight in grams: ");
        fgets(buffer, sizeof(buffer), stdin);
    }

    printf("Enter booking month (1 - 12): ");
    fgets(buffer, sizeof(buffer), stdin);

    while(sscanf(buffer, "%d", &globalMonth[recordcount]) != 1 || globalMonth[recordcount] < 1 || globalMonth[recordcount] > 12){
        printf("Invalid input. Enter month 1-12: ");
        fgets(buffer, sizeof(buffer), stdin);
    }
    
    globalStatus[recordcount] = 0;
    recordcount++;
    printf("Parcel booked successfully!\n");
}

double computeCharge()
{
    int extra_weight, extra_kg;
    for(int i = 0; i < recordcount; i++){
        if(globalWeight[i] < 500){
            globalCharge[i] = BASE_CHARGE;
        }
        else{
           extra_weight = globalWeight[i] - 500;
           extra_kg = (extra_weight + 999) / 1000;
           globalCharge[i] = BASE_CHARGE + (extra_kg * CHARGE_PER_KILO);
        }
    }
    return 0;

}

double displayReceipt()
{
    if(recordcount == 0){
        printf("\nNo parcel data to display.\n");
        return 0;
    }

    printf("\n%-10s %-20s %20s %-8s %-12s %-10s\n", "Code", "Sender", "District", "Weight", "Status", "Charge");
    printf("--------------------------------------------------------------------\n");

    for(int i = 0; i < recordcount; i++){
        printf("%-10s %-20s %-20s %-8d %-12s %-10.2f\n", globalTrackingCode[i], globalSender[i], globalDistrict[i],
        globalWeight[i], getStatusString(globalStatus[i]), globalCharge[i]);
    }
    printf("--------------------------------------------------------------------\n");
    return 0;
}

void updateParcelStatus(){
    char code[20];
    char buffer[50];
    int pos, found, newStatus;

    printf("\nEnter tracking code to update: ");
    fgets(buffer, sizeof(buffer), stdin);
    clear_newline(buffer);
    sscanf(buffer, "%19s", code);

    searchParcel(code, &pos, &found);
    if(!found){
        printf("Parcel not found.\n");
        return;
    }

    printf("Current status: %s\n", getStatusString(globalStatus[pos]));


    if(globalStatus[pos] == 2){
        printf("Delivered parcels cannot change status.\n");
        return;
    }

    printf("Select new status.\n");
    printf("0. Booked\n1. In Transit\n2. Delivered\n3. Returned\nChoice: ");

    fgets(buffer, sizeof(buffer), stdin);
    while(sscanf(buffer, "%d", &newStatus) != 1 || newStatus < 0 || newStatus > 3){
        printf("Invalid status. Enter 0, 1, 2, or 3: ");
        fgets(buffer, sizeof(buffer), stdin);
    }

    if(globalStatus[pos] == 2 && newStatus != 2){
        printf("Error: Cannot change Delivered state.\n");
    }
    else{
        globalStatus[pos] = newStatus;
        printf("Status updated to %s.\n", getStatusString(newStatus));
    }
}


void trackByCode(){
    char code[20];
    int pos, found;
    char buffer[50];

    printf("\nEnter tracking code to track: ");
    fgets(buffer, sizeof(buffer), stdin);
    clear_newline(buffer);
    sscanf(buffer, "%19s", code);

    searchParcel(code, &pos, &found);
    if(found){
        printf("\n---- Parcel Found ----\n");
        printf("Code:     %s\n", globalTrackingCode[pos]);
        printf("Sender:   %s\n", globalSender[pos]);
        printf("District: %s\n", globalDistrict[pos]);
        printf("Weight:   %d g\n", globalWeight[pos]);
        printf("Status:   %s\n", getStatusString(globalStatus[pos]));
        printf("Charge:   %.2f TK\n", globalCharge[pos]);
    }
    else{
        printf("Parcel with code %s not found.\n", code);
    }
    
}


void parcelbyDistrict(){

    char searchDistrict[31];
    int found  = 0;

    printf("\nEnter district: ");
    fgets(searchDistrict, 31, stdin);
    clear_newline(searchDistrict);

    printf("\n----Parcels in %s ----\n", searchDistrict);
    for(int i =0 ; i < recordcount; i++){
        if(strcmp(globalDistrict[i], searchDistrict) == 0){
            printf("Code: %s, Sender: %s, Status: %s\n", globalTrackingCode[i], globalSender[i], getStatusString(globalStatus[i]));
            found = 1;
        }
    }

    if(!found){
        printf("No parcels found.\n");
    }
}

void revenueReport(){
    double revenueMatrix[4][12] = {0};

    for(int i =0; i < recordcount; i++){
        int s = globalStatus[i];
        int m = globalMonth[i];
        revenueMatrix[s][m] = revenueMatrix[s][m] + globalCharge[i];
    }

    printf("\n-----Revenue Report by Status and Month ---\n");
    printf("%-12s", "Status/Month");
    for(int m = 0; m < 12; m++){
        printf(" %6d", m + 1);
    }
    printf("\n-------------------------------------------------------\n");

    for(int s = 0; s < 4; s++){
        printf("%-12s", getStatusString(s));
        for(int m =0; m < 12; m++){
            printf(" %6.1f", revenueMatrix[s][m]);
        }
        printf("\n");
    }
}

void save_to_file(){
    FILE *outp = fopen("courier_data.txt", "w");
    if(outp == NULL){
        printf("Cannot open file.\n");
        return;
    }

    for(int i = 0; i < recordcount; i++){
        fprintf(outp, "%s|%s|%s|%d|%d|%d\n", globalTrackingCode[i], globalSender[i], globalDistrict[i],
                      globalWeight[i], globalStatus[i], globalMonth[i]);
    }

    fclose(outp);
}

void load_from_file(){

    FILE *inp = fopen("courier_data.txt", "r");
    char line[150];
    recordcount = 0;
    if(inp == NULL){
        
        return;
    }

    while(fgets(line, sizeof(line), inp) != NULL){
        if(recordcount >= MAX) {break;}

        clear_newline(line);

        char *token = strtok(line, "|");
        if(token == NULL){
            continue;
        }
        strcpy(globalTrackingCode[recordcount], token);

        token = strtok(NULL, "|");
        if(token != NULL){
            strcpy(globalSender[recordcount], token);
        }

        token = strtok(NULL, "|");
        if(token != NULL){
            globalWeight[recordcount] = atoi(token);
        }

        token = strtok(NULL, "|");
        if(token != NULL){
            globalStatus[recordcount] = atoi(token);
        }

        token = strtok(NULL, "|");
        if(token != NULL){
            globalMonth[recordcount] = atoi(token);
        }

        recordcount++;
    }
    fclose(inp);
}
int main(void){
    int menuChoice = -1;
    char buffer[50];
   
    print_banner();
    load_from_file();
    computeCharge();

    while(menuChoice != 0){
        print_menu();
       fgets(buffer, sizeof(buffer), stdin);

       if(sscanf(buffer, "%d", &menuChoice) != 1){
        printf("\nInvalid choice. Please enter a number.\n");
        continue;
       }

        switch(menuChoice)
        {
            case 1:
               inputParcelData();
               computeCharge();
               break;

            case 2:
                updateParcelStatus();
                break;
            
            case 3:
                trackByCode();
                break;
            
            case 4:
                parcelbyDistrict();
                break;
            
            case 5:
                revenueReport();
                break;

            case 6: 
                displayReceipt();
                break;
            case 0:
                save_to_file();
                printf("\nData saved. Exiting...\n");
                break;

            default:
                printf("\nInvalid choice. Please choose between 0 - 6.\n");
                break;

        }
          
    }

  
    return 0;
}
