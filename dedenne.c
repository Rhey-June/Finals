#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>


void bootScreen();
void accessMenu();
void registerPage();
int loginPage(char loggedUser[], char role[]);
void citizenPage(char username[]);
void submitComplaint(char username[]);
int typeofComplaint();
void viewBulletinBoard();
void governmentPage();
void governmentRespondToAppeal();
const char* getComplaintType(int type);


void bootScreen(){
    printf("==============================================\n");
    printf("     CITIZEN FEEDBACK AND COMPLAINT SYSTEM    \n");
    printf("==============================================\n");
    printf("          Welcome to the System!              \n");
    printf("        Connecting Citizens & Government      \n");
    printf("----------------------------------------------\n");
    printf("       Developed by: Rhey, Cyrus and Paul      \n");
    printf("      Course: Programming Logic and Design    \n");
    printf("==============================================\n\n");
}

// Main menu
void accessMenu(){
    int choice;
    char loggedUser[100] = "";
    char role[50] = "";

    while(1){
        printf("============ MAIN MENU ============\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        getchar();

        switch(choice){
            case '1':
                registerPage();
                break;
            case '2':
                if (loginPage(loggedUser, role)) {
                    if (strcmp(role, "citizen") == 0) {
                        citizenPage(loggedUser);
                    } else if (strcmp(role, "government") == 0) {
                        governmentPage();
                    } else {
                        printf("Unknown role. Access denied.\n");
                    }
                }
                break;
            case '3':
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid input. Try again.\n\n");
        }
    }
}

// Registration
void registerPage(){
    FILE *usersDB = fopen("usersDB.txt", "a");
    if (usersDB == NULL){
        perror("File Open Unsuccessfully");
        exit(EXIT_FAILURE);
    }
    else{
    char username[50], password[50];

    printf("\n============ REGISTRATION PAGE ============\n");
    printf("Enter your username: ");
    scanf("%s", username);
    getchar();
    printf("Enter your desired password: ");
    scanf("%s", password);
    getchar();

    fprintf(usersDB, "%s,%s,citizen\n", username, password);
    fclose(usersDB);

    printf("\nRegistration successful!.\n\n");
    citizenPage(username);
    }
}
// Login
int loginPage(char loggedUser[], char role[]) {
    FILE *usersDB = fopen("usersDB.txt", "r");
    if (usersDB == NULL) {
        perror("File Open Unsuccessfully");
        return 0;
    }
    else{
    char username[50], password[50];
    char fileUser[50], filePass[50], fileRole[50];
    char line[200];
    int found = 0;

    printf("\n============ LOGIN PAGE ============\n");
    printf("Enter your username: ");
    scanf("%s", username);
    getchar();
    printf("Enter your password: ");
    scanf("%s", password);
    getchar();

    while (fgets(line, sizeof(line), usersDB)) {
        line[strcspn(line, "\n")] = 0;
        sscanf(line, "%[^,],%[^,],%s", fileUser, filePass, fileRole);

        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            found = 1;
            strcpy(loggedUser, fileUser);
            strcpy(role, fileRole);
            printf("Login successful!n\n");
            break;
        }
    }
    fclose(usersDB);
    if (!found) {
        printf("Invalid username or password\n");
    }
    return found;
    }   
}

// Citizen page
void citizenPage(char username[]){
    int choice;
    while(1){
        viewBulletinBoard();
        printf("============ CITIZEN PAGE ============\n");
        printf("Welcome, %s!\n", username);
        printf("1. Submit a Complaint\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                submitComplaint(username);
                break;
            case 2:
                printf("Logging out...\n\n");
                return;
            default:
                printf("Invalid choice. Try again.\n\n");
        }
    }
}

// Submit complaint
void submitComplaint(char username[]){
    FILE *complaintsDB = fopen("complaintsDB.txt", "a");
    if (complaintsDB == NULL){
        perror("File Open Unsuccessfully");
        exit(EXIT_FAILURE);
    }
    else{
    int type = typeofComplaint();
    char desc[500];

    getchar();
    printf("Enter your complaint description:");
    fgets(desc, sizeof(desc), stdin);
    desc[strcspn(desc, "\n")] = '\0';

    fprintf(complaintsDB, "User: %s | Type: %d | Description: %s | Response: Pending\n", username, type, desc);

    fclose(complaintsDB);
    printf("\nYour complaint has been submitted successfully!\n\n");
    }
}

// Choose complaint type
int typeofComplaint() {
    int type;
    printf("============ Choose the type of complaint ============\n");
    printf("1. Infrastructure Issues\n");
    printf("2. Public Services\n");
    printf("3. Environmental Concerns\n");
    printf("4. Social Services\n");
    printf("5. Others\n");
    printf("Enter choice: ");
    scanf("%d", &type);
    return type;
}

// Map complaint type to string
const char* getComplaintType(int type) {
    switch (type) {
        case 1: return "Infrastructure";
        case 2: return "Public Services";
        case 3: return "Environmental";
        case 4: return "Social Services";
        case 5: return "Others";
        default: return "Unknown";
    }
}

void viewBulletinBoard(){
    FILE *complaintsDB = fopen("complaintsDB.txt", "r");
    if (complaintsDB == NULL) {
        perror("File Open Unsuccessfully");
        exit(EXIT_FAILURE);
        return;
    }
    else{
    printf("\n=================================================================================================================\n");
    printf("                                           BULLETIN BOARD                                                        \n");
    printf("=================================================================================================================\n");
    printf("%-15s | %-20s | %-45s | %-20s\n", "User", "Type of Complaint", "Description", "Response");
    printf("-----------------------------------------------------------------------------------------------------------------\n");

    char user[50], desc[500], response[500];
    int type;
    char line[1024];
    while (fgets(line, sizeof(line), complaintsDB)) {
        if (sscanf(line, "User: %[^|] | Type: %d | Description: %[^|] | Response: %[^\n]",
                   user, &type, desc, response) == 4) {
            printf("%-15s | %-20s | %-45s | %-20s\n", user, getComplaintType(type), desc, response);
        }
    }
    fclose(complaintsDB);

    printf("=================================================================================================================\n\n");
    }
}


void governmentPage() {
    int choice;
    while (1) {
        viewBulletinBoard();
        printf("========== GOVERNMENT PAGE ==========\n");
        printf("1. Respond to a Complaint\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                governmentRespondToAppeal();
                break;
            case 2:
                printf("Logging out...\n\n");
                return;
            default:
                printf("Invalid choice. Try again.\n\n");
        }
    }
}

void governmentRespondToAppeal() {
    FILE *complaintsDB = fopen("complaintsDB.txt", "r");
    if (complaintsDB == NULL) { 
        perror("File Open Unsuccessfully");
        return; 
    }
    else{
    char lines[100][1024]; 
    int count = 0;


    while (fgets(lines[count], sizeof(lines[count]), complaintsDB)) {

        if (lines[count][strlen(lines[count]) - 1] != '\n') {
            strcat(lines[count], "\n");
        }
        count++;
    }
    fclose(complaintsDB);

    if (count == 0) {
        printf("No pending appeals.\n");
        return;
    }


    printf("\n=================== APPEALS LIST ===================\n");
    printf("%-3s | %-15s | %-20s | %-45s | %-20s\n", "#", "User", "Type of Complaint", "Description", "Response");
    printf("---------------------------------------------------------------------------------------------------------------\n");

    char user[50], desc[500], response[500];
    int type;

    for (int i = 0; i < count; i++) {
        if (sscanf(lines[i], "User: %[^|] | Type: %d | Description: %[^|] | Response: %[^\n]",
                   user, &type, desc, response) == 4) {
            printf("%-3d | %-15s | %-20s | %-45s | %-20s\n",
                   i + 1, user, getComplaintType(type), desc, response);
        }
    }

    int choice;
    printf("\nEnter the corresponding number of the complaint you want to respond to: ");
    scanf("%d", &choice);
    getchar(); 

    if (choice < 1 || choice > count) {
        printf("Invalid choice.\n");
        return;
    }

    char responseText[500];
    printf("Enter your response: ");
    fgets(responseText, sizeof(responseText), stdin);
    responseText[strcspn(responseText, "\n")] = '\0';

    FILE *temp = fopen("complaint_temp.txt", "w");
    if (temp == NULL) {
        perror("File Open Unsuccessfully");
        exit(EXIT_FAILURE);
        return;
    }
    else{
    for (int i = 0; i < count; i++) {
        if (i == choice - 1) { 
            char *pos = strstr(lines[i], "Response: Pending");
            if (pos) {
                strcpy(pos, "Response: ");
                strcat(lines[i], responseText);
                strcat(lines[i], "\n");
            }
        }
        fputs(lines[i], temp);
    }
        fclose(temp);
        remove("complaintsDB.txt");
        rename("complaint_temp.txt", "complaintsDB.txt");
        printf("\nResponse submitted successfully!\n\n");
        }
    }
}
int main() {
    bootScreen();
    accessMenu();
    return 0;
}
