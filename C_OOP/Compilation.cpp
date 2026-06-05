#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <bits/fs_fwd.h>


#define MAX 256
#define MAX_LINE 256

int choice = 0, task=0,exit_flag = 0, response, Exit=1, count, *found_indices;
char username[50], password[50];
char line[MAX];
const char *filename;

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 50

char*** getData(const char* filename, int* rowCount) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: The file '%s' was not found.\n", filename);
        return NULL;
    }

    char*** data = static_cast<char ***>(malloc(sizeof(char**)));
    if (!data) {
        fclose(file);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    *rowCount = 0;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';

        char* tokens[MAX_COLUMNS];
        int colCount = 0;
        char* token = strtok(line, ",");

        while (token && colCount < MAX_COLUMNS) {
            tokens[colCount] = strdup(token);
            if (!tokens[colCount]) {
                for (int i = 0; i < colCount; i++) free(tokens[i]);
                for (int i = 0; i < *rowCount; i++) {
                    for (int j = 0; data[i][j]; j++) free(data[i][j]);
                    free(data[i]);
                }
                free(data);
                fclose(file);
                return NULL;
            }
            colCount++;
            token = strtok(NULL, ",");
        }

        char** row = static_cast<char **>(malloc((colCount + 1) * sizeof(char*)));
        if (!row) {
            for (int i = 0; i < colCount; i++) free(tokens[i]);
            for (int i = 0; i < *rowCount; i++) {
                for (int j = 0; data[i][j]; j++) free(data[i][j]);
                free(data[i]);
            }
            free(data);
            fclose(file);
            return NULL;
        }

        memcpy(row, tokens, colCount * sizeof(char*));
        row[colCount] = NULL;

        char*** temp = static_cast<char ***>(realloc(data, (*rowCount + 1) * sizeof(char**)));
        if (!temp) {
            for (int i = 0; i < colCount; i++) free(tokens[i]);
            free(row);
            for (int i = 0; i < *rowCount; i++) {
                for (int j = 0; data[i][j]; j++) free(data[i][j]);
                free(data[i]);
            }
            free(data);
            fclose(file);
            return NULL;
        }

        data = temp;
        data[*rowCount] = row;
        (*rowCount)++;
    }

    fclose(file);
    return data;
}

char *validate(const char *filename, const char *IDtype) {
    char *ID = (char *)malloc(10);
    if (!ID) return NULL;

    int found = 0;
    char ***data = NULL;
    int Count = 0;

    do {
        if (data) {
            for (int i = 0; i < Count; i++) free(data[i]);
            free(data);
        }

        data = getData(filename, &Count);
        printf("Enter The %s ID Number: ", IDtype);
        scanf("%9s", ID);

        found = 0;
        for (int j = 0; j < Count; j++) {
            if (data[j][0] && strcmp((const char *)data[j][0], ID) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) printf("ID Number is Invalid. Try Again.\n");
    } while (found == 0);

    for (int i = 0; i < Count; i++) free(data[i]);
    free(data);

    return ID;
}

char* staff_student_name = NULL;

int login(const char *filename, int *exit_flag) {
    char username[50], password[50], line[256];
    int attempts = 3;
    while (attempts > 0) {
        printf("\n----- LOGIN (Attempts left: %d) -----\n", attempts);
        printf("Username: ");
        scanf("%49s", username);
        printf("Password: ");
        scanf("%49s", password);
        FILE *file = fopen(filename, "r");
        if (!file) {
            printf("Error: Cannot open user database\n");
            return 0;
        }
        int authenticated = 0;
        while (fgets(line, sizeof(line), file)) {
            line[strcspn(line, "\n")] = '\0';
            char *file_id = strtok(line, ",");
            char *file_user = strtok(NULL, ",");
            char *file_pass = strtok(NULL, ",");
            if (file_user && file_pass && strcmp(username, file_user) == 0 && strcmp(password, file_pass) == 0) {

                char firstTwo[3] = {0};
                strncpy(firstTwo, file_id, 2);
                char filename2[50];
                if (strcmp(firstTwo, "TP") == 0) {
                    strcpy(filename2, "students_personal.txt");
                } else {
                    strcpy(filename2, "staff_personal.txt");
                }

                FILE *details_file = fopen(filename2, "r");
                if (!details_file) {
                    printf("Error: Cannot open staff details file\n");
                    fclose(file);
                    return 0;
                }

                char details_line[256];
                while (fgets(details_line, sizeof(details_line), details_file)) {
                    details_line[strcspn(details_line, "\n")] = '\0';
                    char *details_id = strtok(details_line, ",");
                    char *details_name = strtok(NULL, ",");
                    if (details_id && details_name && strcmp(file_id, details_id) == 0) {
                        staff_student_name = strdup(details_name);
                        printf("\nLogin successful! \n");
                        break;
                    }
                }
                fclose(file);
                return 1;
            }

        }
        fclose(file);
        attempts--;
        if (attempts > 0) {
            printf("Invalid credentials. Please try again.\n");
        } else {
            printf("Maximum attempts reached. Access denied.\n");
            *exit_flag = 1;
            return 0;
        }
    }
    return 0;
}

void view(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\n===============================================================================================\n");
    char line[MAX];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    printf("\n===============================================================================================\n");
    fclose(file);
}

void Add_data(const char *filename, const char *SD[], int SD_length) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("Error: The file '%s' was not found.\n", filename);
        return;
    }

    fputc('\n', file);

    for (int i = 0; i < SD_length; ++i) {
        fputs(SD[i], file);
        if (i < SD_length - 1) {
            fputc(',', file);
        }
    }
    fclose(file);
}

void delete_data(const char* filename, const char* id_to_delete) {
    FILE *file = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");

    if (file == NULL or temp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char line[512];
    int found = 0;

    while (fgets(line, sizeof(line), file)) {
        char id[100];
        sscanf(line, "%[^,]", id);
        if (strcmp(id, id_to_delete) != 0) {
            fputs(line, temp);
        } else {
            found = 1;
        }
    }

    fclose(file);
    fclose(temp);

    remove(filename);
    rename("temp.txt", filename);

    if (found) {
        printf("Data with ID %s deleted successfully.\n", id_to_delete);
    } else {
        printf("ID %s not found in the file.\n", id_to_delete);
    }
}

void view_specific_data(const char *filename, int search_column, const char *search_value) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: The file '%s' was not found.\n", filename);
        return;
    }

    char line[MAX_LINE];
    int found = 0;

    while (fgets(line, sizeof(line), file)) {
        char line_copy[MAX_LINE];
        strcpy(line_copy, line);
        char *tokens[50];
        int i = 0;
        char *token = strtok(line_copy, ",\n");

        while (token && i < 50) {
            tokens[i] = token;
            i++;
            token = strtok(NULL, ",\n");
        }

        if (search_column < i && strcmp(tokens[search_column], search_value) == 0) {
            printf("[");
            for (int j = 0; j < i; j++) {
                printf("\"%s\"", tokens[j]);
                if (j < i - 1) printf(", ");
            }
            printf("]\n");
            found = 1;
        }
    }
    fclose(file);
}

void freeData(char*** data, int rowCount) {
    if (!data) return;

    for (int i = 0; i < rowCount; i++) {
        if (data[i]) {
            for (int j = 0; data[i][j]; j++) {
                free(data[i][j]);
            }
            free(data[i]);
        }
    }
    free(data);
}

void update_data(const char *filename, const char *ID, int update_column, const char *new_value) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("File Not Found\n");
        return;
    }

    char line[MAX_LINE];
    char updated_lines[1000][MAX_LINE];
    int line_count = 0;
    int updated = 0;

    while (fgets(line, sizeof(line), file)) {
        char line_copy[MAX_LINE];
        strcpy(line_copy, line);
        char *tokens[50];
        int i = 0;
        char *token = strtok(line_copy, ",\n");

        while (token && i < 50) {
            tokens[i++] = token;
            token = strtok(NULL, ",\n");
        }

        if (i > 0 && strcmp(tokens[0], ID) == 0) {
            if (update_column < i) {
                tokens[update_column] = (char *)new_value;
                updated = 1;
            }
        }

        char new_line[MAX_LINE] = "";
        for (int j = 0; j < i; ++j) {
            strcat(new_line, tokens[j]);
            if (j < i - 1) strcat(new_line, ",");
        }
        strcat(new_line, "\n");
        strcpy(updated_lines[line_count++], new_line);
    }

    fclose(file);

    if (updated) {
        file = fopen(filename, "w");
        if (!file) {
            printf("Error writing to file\n");
            return;
        }
        for (int i = 0; i < line_count; ++i) {
            fputs(updated_lines[i], file);
        }
        fclose(file);
    } else {
        printf("Record with ID '%s' not found.\n", ID);
    }
}

int main() {
    do {
        choice = 0;
        while (choice < 1 || choice > 5) {
            printf("\n---------------------Main Menu-------------------\n Welcome To LabVault!\n Please Choose What You Would Like To Login As:\n 1. Admin\n 2. Lab Technician\n 3. Student\n 4. Department Head\n 5. Shutdown\n Enter The Number Accordingly: ");
            scanf("%d", &choice);

            if (choice < 1 || choice > 5) {
                printf("Invalid Choice");
            }
        }

        exit_flag = 0;
        switch (choice) {
            case 1: {
                filename = "admin_accounts.txt";
                if (login(filename, &exit_flag)){
                     do {
                        printf("\n---------------------Admin Menu-------------------\n Welcome Back %s!\n Please Choose Which Task You Would Like:\n 1. Add New Equipment\n 2. Remove Equipment\n 3. Update Equipment Information\n 4. View Equipment Inventory\n 5. Exit\n Enter The Number Accordingly: ",staff_student_name);
                        scanf("%d", &task);
                        switch (task) {
                            case 1: {
                                response = 1;
                                while (response == 1) {
                                    printf("------------Add New Equipment---------------\n");
                                    char equipment_ID[50], name[50], model[50], condition[50], location[50], category[50], status[50], current_holder[50];
                                    const char *equipment_data[8];
                                    printf("Enter Equipment ID: ");
                                    scanf("%s", equipment_ID);
                                    printf("Enter Equipment Name: ");
                                    scanf(" %[^\n]", name);
                                    printf("Enter Equipment Model: ");
                                    scanf(" %[^\n]", model);
                                    printf("Enter Equipment Category: ");
                                    scanf(" %[^\n]", category);
                                    printf("Enter Equipment Condition: ");
                                    scanf(" %[^\n]", condition);
                                    printf("Enter Equipment Status: ");
                                    scanf(" %[^\n]", status);
                                    printf("Enter Equipment Current Holder: ");
                                    scanf(" %[^\n]", current_holder);
                                    printf("Enter Equipment Location: ");
                                    scanf(" %[^\n]", location);
                                    equipment_data[0] = equipment_ID;
                                    equipment_data[1] = name;
                                    equipment_data[2] = model;
                                    equipment_data[3] = category;
                                    equipment_data[4] = condition;
                                    equipment_data[5] = status;
                                    equipment_data[6] = current_holder;
                                    equipment_data[7] = location;
                                    Add_data("Equipment Master List.txt", equipment_data, 8);

                                    int inventoryCount;
                                    char*** inventory_data = getData("inventory_summary.txt", &inventoryCount);
                                    int available = 0, total_quantity = 0;
                                    for (int j = 0; j < inventoryCount; j++) {
                                        if (strcmp(inventory_data[j][0], category) == 0) {
                                            available = atoi(inventory_data[j][2]);
                                            total_quantity = atoi(inventory_data[j][1]);
                                            available++;
                                            total_quantity++;
                                            break;
                                        }
                                    }
                                    char available_str[20], total_quantity_str[20];
                                    snprintf(available_str, sizeof(available_str), "%d", available);
                                    snprintf(total_quantity_str, sizeof(total_quantity_str), "%d", total_quantity);
                                    update_data("inventory_summary.txt", category, 2, available_str);
                                    update_data("inventory_summary.txt", category, 1, total_quantity_str);

                                    printf("Would You Like to Add Other Equipment? \n 1. Yes \n 2. No \n ");
                                    scanf("%d", &response);
                                    while (response < 1 || response > 2) {
                                        printf(" The Number Entered Is Invalid Try Again \n");
                                        printf("Would You Like to Add Other Equipment? \n 1. Yes \n 2. No \n ");
                                        scanf("%d", &response);
                                    }

                                }
                                break;
                            }
                            case 2: {
                                int response = 1;
                                while (response == 1) {
                                    printf("------------Remove Equipment---------------\n");
                                    char id[50];
                                    printf("Enter Equipment ID to delete: ");
                                    scanf("%s", id);
                                    int equipmentCount;
                                    char*** equipment_data = getData("Equipment Master List.txt", &equipmentCount);
                                    if (!equipment_data) {
                                        printf("Error reading equipment data.\n");
                                        break;
                                    }
                                    char category[50];
                                    int found = 0;
                                    for (int i = 0; i < equipmentCount; i++) {
                                        if (strcmp(equipment_data[i][0], id) == 0) {
                                            strcpy(category, equipment_data[i][3]);
                                            found = 1;
                                            break;
                                        }
                                    }
                                    if (!found) {
                                        printf("Error: Equipment ID %s not found.\n", id);
                                        break;
                                    }
                                    delete_data("Equipment Master List.txt", id);

                                    int inventoryCount;
                                    char*** inventory_data = getData("inventory_summary.txt", &inventoryCount);
                                    int available = 0, total_quantity = 0;
                                    for (int j = 0; j < inventoryCount; j++) {
                                        if (strcmp(inventory_data[j][0], category) == 0) {
                                            available = atoi(inventory_data[j][2]);
                                            total_quantity = atoi(inventory_data[j][1]);
                                            available--;
                                            total_quantity--;
                                            break;
                                        }
                                    }
                                    char available_str[20], total_quantity_str[20];
                                    snprintf(available_str, sizeof(available_str), "%d", available);
                                    snprintf(total_quantity_str, sizeof(total_quantity_str), "%d", total_quantity);
                                    update_data("inventory_summary.txt", category, 2, available_str);
                                    update_data("inventory_summary.txt", category, 1, total_quantity_str);


                                    printf("Would You Like to delete Other Equipment? \n 1. Yes \n 2. No \n ");
                                    scanf("%d", &response);
                                    while (response < 1 || response > 2) {
                                        printf(" The Number Entered Is Invalid Try Again \n");
                                        printf("Would You Like to delete Other Equipment? \n 1. Yes \n 2. No \n ");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 3: {
                                response = 1;
                                while (response == 1) {
                                    printf("------------Update Equipment Information---------------\n");
                                    char id[50], new_value[100];
                                    int column;
                                    printf("Enter Equipment ID to update: ");
                                    scanf("%s", id);
                                    printf("Enter column index to update (0-ID, 1-Name, 2-Type, 3-Condition, 4-Location): ");
                                    scanf("%d", &column);
                                    printf("Enter new value: ");
                                    scanf(" %[^\n]", new_value);
                                    update_data("Equipment Master List.txt", id, column, new_value);
                                    printf("Would You Like to Update Other Equipment? \n 1. Yes \n 2. No \n ");
                                    scanf("%d", &response);
                                    while (response < 1 || response > 2) {
                                        printf(" The Number Entered Is Invalid Try Again \n");
                                        printf("Would You Like to Update Other Equipment? \n 1. Yes \n 2. No \n ");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 4: {
                                int view_option;
                                response = 1;
                                while (response == 1) {
                                    printf("------------View Equipment Inventory---------------\n");
                                    printf("Choose View Option:\n 1. View All Equipment\n 2. View Specific Equipment\nEnter your choice: ");
                                    scanf("%d", &view_option);

                                    if (view_option == 1) {
                                        view("Equipment Master List.txt");
                                    }
                                    else if (view_option == 2) {
                                        int column;
                                        char value[100];
                                        printf("Enter the column index to filter by:\n");
                                        printf(" 0-ID, 1-Name, 2-Model, 3-Category, 4-Condition, 5-Status, 6-Current Holder, 7-Location\n");
                                        printf("Your choice: ");
                                        scanf("%d", &column);
                                        printf("Enter the value to search for in that column: ");
                                        scanf(" %[^\n]", value);

                                        view_specific_data("Equipment Master List.txt", column, value);
                                    }
                                    else {
                                        printf("Invalid choice. Please select 1 or 2.\n");
                                    }
                                    printf("Would You Like to View Other Equipment? \n 1. Yes \n 2. No \n ");
                                    scanf("%d", &response);
                                    while (response < 1 || response > 2) {
                                        printf(" The Number Entered Is Invalid Try Again \n");
                                        printf("Would You Like to View Other Equipment? \n 1. Yes \n 2. No \n ");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 5: {
                                printf("------------Exit---------------\n");
                                exit_flag = 1;
                                break;
                            }
                        }
                    }while (exit_flag == 0);
                }
                break;
            }
            case 2: {
                filename = "technician_accounts.txt";
                if (login(filename, &exit_flag)) {
                     do {
                        printf("\n---------------------Lab Technician Menu-------------------\n Welcome Back %s!\n Please Choose Which Task You Would Like:\n 1. Issue Equipment to Students \n 2. Return Equipment\n 3. Search Equipment\n 4. Generate Equipment Usage Report\n 5. Exit \n Enter The Number Accordingly: ",staff_student_name);
                        scanf("%d", &task);
                        switch (task) {
                            case 1: {
                                response=1;
                                while (response == 1) {
                                    int num= (int)sizeof("issued.txt");;
                                    printf("------------Issue Equipment to Students---------------");
                                    printf("\n These Are The Available Equipment :");
                                    view_specific_data("Equipment Master List.txt",5,"available");
                                    printf("===================================================================== \n ");
                                    char *StudentID =  validate("student_accounts.txt","Student");
                                    char *EquipmentID = validate("Equipment Master List.txt","Equipment");

                                        int staffCount;
                                        char*** staff_data = getData("staff_personal.txt", &staffCount);
                                        char* staff_id = NULL;
                                        for (int j = 0; j < staffCount; j++) {
                                            if (strcmp(staff_data[j][1], staff_student_name) == 0) {
                                                staff_id = staff_data[j][0];
                                                break;
                                            }
                                        }

                                        int equipCount;
                                        char*** equipment_data = getData("Equipment Master List.txt", &equipCount);
                                        char condition[50] = "-";
                                        char category[50] = "-";
                                        for (int j = 0; j < equipCount; j++) {
                                            if (strcmp(equipment_data[j][0], EquipmentID) == 0) {
                                                strcpy(condition, equipment_data[j][4]);
                                                strcpy(category, equipment_data[j][3]);
                                                break;
                                            }
                                        }
                                        int inventoryCount;
                                        char*** inventory_data = getData("inventory_summary.txt", &inventoryCount);
                                        int available = 0, in_use = 0;
                                        for (int j = 0; j < inventoryCount; j++) {
                                            if (strcmp(inventory_data[j][0], category) == 0) {
                                                available = atoi(inventory_data[j][2]);
                                                in_use = atoi(inventory_data[j][3]);
                                                available -= 1;
                                                in_use += 1;
                                                break;
                                            }
                                        }
                                        char available_str[20], in_use_str[20];
                                        sprintf(available_str, "%d", available);
                                        sprintf(in_use_str, "%d", in_use);
                                        update_data("inventory_summary.txt", category, 2, available_str);
                                        update_data("inventory_summary.txt", category, 3, in_use_str);



                                        time_t t = time(NULL);
                                        struct tm tm = *localtime(&t);
                                        char date[11], return_date[11];
                                        strftime(date, sizeof(date), "%Y-%m-%d", &tm);

                                        char code[10];
                                        sprintf(code, "T1%03d", num);
                                        num =num + 1;

                                        printf("When Should The Equipment Be Returned? (YYYY-MM-DD): ");
                                        scanf("%s", return_date);

                                        const char *SD[] = {
                                            code,                  // transaction_id
                                            EquipmentID,           // equipment_id
                                            StudentID,             // student_id
                                            staff_id,              // issued_by
                                            date,                  // date_out
                                            return_date,           // due_date
                                            "-",                   // date_returned
                                            condition              // condition_out
                                        };
                                        int SD_length = sizeof(SD) / sizeof(SD[0]);
                                        Add_data("issued.txt", SD, SD_length);

                                    update_data("Equipment Master List.txt", EquipmentID, 5, "borrowed");
                                    update_data("Equipment Master List.txt", EquipmentID, 6, StudentID);
                                    printf("Would You Like to Issue Other Equipment? \n 1. Yes \n 2. No \n Enter your number Accordingly: ");
                                    scanf("%d", &response);
                                    while (response < 1 || response > 2) {
                                        printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
                                        response =1;
                                    }
                                }
                                break;
                            }
                            case 2: {
                                response = 1;
                                while (response == 1) {
                                    printf("\n------------Return Equipment---------------\n");
                                    char *StudentID = validate("student_accounts.txt", "Student");
                                    char *TransactionID = validate("issued.txt", "Transaction");
                                    int TransactionCount;
                                    char*** Transaction_data = getData("issued.txt", &TransactionCount);
                                    int found = 0;
                                    char EquipmentID[50] = "";
                                    char LabTechID[50] = "";
                                    char IssueDate[20] = "";
                                    char DueDate[20] = "";

                                    for (int j = 0; j < TransactionCount; j++) {
                                        if (strcmp(Transaction_data[j][0], TransactionID) == 0 &&
                                            strcmp(Transaction_data[j][2], StudentID) == 0) {
                                            strcpy(EquipmentID, Transaction_data[j][1]);
                                            strcpy(LabTechID, Transaction_data[j][3]);
                                            strcpy(IssueDate, Transaction_data[j][4]);
                                            strcpy(DueDate, Transaction_data[j][5]);
                                            found = 1;
                                            break;
                                        }
                                    }

                                    if (!found) {
                                        printf("\nError: Transaction not found!\n");
                                        freeData(Transaction_data, TransactionCount);
                                        continue;
                                    }
                                    printf("\nTransaction Details:\n");
                                    printf("Transaction ID: %s\n", TransactionID);
                                    printf("Equipment ID: %s\n", EquipmentID);
                                    printf("Student ID: %s\n", StudentID);
                                    printf("Lab Tech ID: %s\n", LabTechID);
                                    printf("Issue Date: %s\n", IssueDate);
                                    printf("Due Date: %s\n", DueDate);
                                    int confirm;
                                    printf("\nIs this the correct transaction to return?\n");
                                    printf("0. No\n1. Yes\nEnter your choice: ");
                                    scanf("%d", &confirm);

                                    if (!confirm) {
                                        printf("\nReturn cancelled.\n");
                                        freeData(Transaction_data, TransactionCount);
                                        continue;
                                    }
                                    time_t t = time(NULL);
                                    struct tm tm = *localtime(&t);
                                    char ReturnDate[11];
                                    strftime(ReturnDate, sizeof(ReturnDate), "%Y-%m-%d", &tm);
                                    update_data("issued.txt", TransactionID, 6, ReturnDate);
                                    printf("\nTransaction record updated with return date.\n");
                                    int equipCount;
                                    char*** equipData = getData("Equipment Master List.txt", &equipCount);
                                    char category[50] = "";
                                    for (int k = 0; k < equipCount; k++) {
                                        if (strcmp(equipData[k][0], EquipmentID) == 0) {
                                            strcpy(category, equipData[k][3]);
                                            break;
                                        }
                                    }
                                    freeData(equipData, equipCount);
                                    if (strlen(category) == 0) {
                                        printf("\nWarning: Could not find equipment category!\n");
                                    }
                                    update_data("Equipment Master List.txt", EquipmentID, 5, "available");
                                    update_data("Equipment Master List.txt", EquipmentID, 6, "-");
                                    printf("Equipment status updated to 'available'.\n");

                                    int inventoryCount;
                                    char*** inventory_data = getData("inventory_summary.txt", &inventoryCount);
                                    int available = 0, in_use = 0;
                                    for (int j = 0; j < inventoryCount; j++) {
                                        if (strcmp(inventory_data[j][0], category) == 0) {
                                            available = atoi(inventory_data[j][2]);
                                            in_use = atoi(inventory_data[j][3]);
                                            available += 1;
                                            in_use -= 1;
                                            break;
                                        }
                                    }
                                    char available_str[20], in_use_str[20];
                                    sprintf(available_str, "%d", available);
                                    sprintf(in_use_str, "%d", in_use);
                                    update_data("inventory_summary.txt", category, 2, available_str);
                                    update_data("inventory_summary.txt", category, 3, in_use_str);

                                    printf("\nEquipment returned successfully!\n");
                                    printf("Return Date: %s\n", ReturnDate);
                                    freeData(Transaction_data, TransactionCount);
                                    printf("\nWould you like to return another piece of equipment?\n");
                                    printf("1. Yes\n2. No\nEnter your choice: ");
                                    scanf("%d", &response);

                                    while (response < 1 || response > 2) {
                                        printf("Invalid input! Please enter 1 or 2: ");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 3: {
                                response=1;
                                while (response == 1) {
                                    printf("------------Search Equipment---------------\n Would you like to search for equipment using\n 1. Name\n 2. ID\n 3. Category\n Enter your Number Accordingly: ");
                                    scanf("%d", &task);
                                    int done=1;
                                    if (task == 1) {
                                        do {
                                            printf("------------Search Equipment-> Name---------- \n Enter Equipment Name: ");
                                            char name[150];
                                            scanf(" %[^\n]", name);
                                            view_specific_data("Equipment Master List.txt",1,name);
                                            printf("Would you like to search for another piece of equipment using its name?\n 1. Yes\n 2. No\n Enter your number Accordingly: ");
                                            scanf("%d", &done);
                                            while (done < 1 || done > 2) {
                                                printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
                                                done =1;
                                            }
                                        } while (done==1);
                                        } else if (task == 2) {
                                            do {
                                                printf("------------Search Equipment-> ID---------- \n Enter Equipment ID: ");
                                                char ID[50];
                                                scanf("%s", ID);
                                                view_specific_data("Equipment Master List.txt",0,ID);
                                                printf("Would you like to search for another piece of equipment using its ID?\n 1. Yes\n 2. No\n Enter your number Accordingly: ");
                                                scanf("%d", &done);
                                                while (done < 1 || done > 2) {
                                                    printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
                                                    done =1;
                                                }
                                            } while (done==1);
                                        } else if (task == 3) {
                                            do {
                                                printf("------------Search Equipment-> Category---------- \n Enter Equipment Category: ");
                                                char Category[50];
                                                scanf("%s", Category);
                                                view_specific_data("Equipment Master List.txt",3,Category);
                                                printf("Would you like to search for another piece of equipment using its name?\n 1. Yes\n 2. No\n Enter your number Accordingly: ");
                                                scanf("%d", &done);
                                                while (done < 1 || done > 2) {
                                                    printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
                                                    done =1;
                                                }
                                            } while (done==1);
                                        }
                                    while (task < 1 || task > 3) {
                                        printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
                                        done =1;
                                    }
                                    printf("\nWould You Like To Stop Searching For Equipment?\n 0. Yes\n 1. No\n Enter your number Accordingly: ");
                                    scanf("%d", &response);
                                }
                                break;
                            }
                            case 4: {
                                printf("------------Generate Equipment Usage Report---------------");
                                int rowCount;
                                char*** issued_data = getData("issued.txt", &rowCount);
                                if (!issued_data || rowCount == 0) {
                                    printf("No data found!\n");
                                    break;
                                }

                                for (int i = 1; i < rowCount; i++) {printf("\n---------------------------------------------------------------- \n [TRANSACTION NUMBER:%s] \n Student ID: %s \n Equipment ID: %s \n Date: %s \n",issued_data[i][0], issued_data[i][2], issued_data[i][1], issued_data[i][4]);}
                                }
                            case 5: {
                                printf("------------Exit---------------");
                                exit_flag = 1;
                                break;
                            }
                        }
                    }while (exit_flag == 0);
                }
                break;
            }
            case 3: {
                filename = "student_accounts.txt";
                if (login(filename, &exit_flag))  {
                    do{
                        printf("\n---------------------Student Menu-------------------\n Welcome Back %s!\n Please Choose Which Task You Would Like:\n 1. View Available Equipment \n 2. Request to Borrow Items\n 3. Check Status of Requests\n 4. View Borrowing History \n 5. Exit \n Enter The Number Accordingly: ",staff_student_name);
                        scanf("%d", &task);
                        switch (task) {
                            case 1: {
                                response=1;
                                while (response == 1) {
                                    printf("------------View Available Equipment---------------");
                                    view_specific_data("Equipment Master List.txt", 5, "available");
                                    break;
                                }
                                break;
                            }
                            case 2: {
                                response=1;
                                while (response == 1) {
                                    printf("------------Request to Borrow Items---------------");
                                    int num =  (int)sizeof("requests.txt");
                                    view_specific_data("Equipment Master List.txt", 5, "available");

                                    int studentCount;
                                    char*** student_data = getData("students_personal.txt", &studentCount);
                                    if (!student_data) {
                                        printf("Error: Could not load student data!\n");
                                        break;
                                    }

                                    char* student_id = NULL;
                                    for (int j = 0; j < studentCount; j++) {
                                        if (student_data[j][1] && strcmp(student_data[j][1], staff_student_name) == 0) {
                                            student_id = student_data[j][0];
                                            break;
                                        }
                                    }

                                    char *EquipmentID = validate("Equipment Master List.txt", "Equipment");
                                    if (!EquipmentID) {
                                        printf("Error: Invalid equipment ID!\n");
                                        freeData(student_data, studentCount);
                                        break;
                                    }

                                    int equipCount;
                                    char*** equipment_data = getData("Equipment Master List.txt", &equipCount);
                                    if (!equipment_data) {
                                        printf("Error: Could not load equipment data!\n");
                                        freeData(student_data, studentCount);
                                        free(EquipmentID);
                                        break;
                                    }

                                    char category[50] = "-";
                                    for (int j = 0; j < equipCount; j++) {
                                        if (equipment_data[j][0] && strcmp(equipment_data[j][0], EquipmentID) == 0) {
                                            strcpy(category, equipment_data[j][3]);
                                            break;
                                        }
                                    }

                                    char code[10];
                                    sprintf(code, "R5%03d", num);
                                    num= num +1;

                                    time_t t = time(NULL);
                                    struct tm tm = *localtime(&t);
                                    char date[11], purpose[100];
                                    strftime(date, sizeof(date), "%Y-%m-%d", &tm);

                                    printf("Enter why you want to borrow the equipment: ");
                                    fgets(purpose, sizeof(purpose), stdin);
                                    purpose[strcspn(purpose, "\n")] = '\0';

                                    const char *SD[] = {
                                        code, student_id, EquipmentID, category, date, "pending", "-", purpose
                                    };
                                    int SD_length = sizeof(SD) / sizeof(SD[0]);

                                    Add_data("requests.txt", SD, SD_length);
                                    update_data("Equipment Master List.txt", EquipmentID, 5, "on hold");
                                    printf("Data added successfully!\n");

                                    freeData(student_data, studentCount);
                                    freeData(equipment_data, equipCount);
                                    free(EquipmentID);
                                    break;
                                }
                                break;
                            }
                            case 3: {
                                response=1;
                                while (response == 1) {
                                    printf("------------Check Status of Requests---------------");
                                    char answer[11];
                                    printf("Enter the Request ID: ");
                                    scanf("%s", answer);
                                    view_specific_data("requests.txt", 0, answer);
                                    break;
                                }
                                break;
                            }
                            case 4: {
                                response=1;
                                while (response == 1) {
                                    printf("------------View Borrowing History---------------");
                                    char staff_student_name[50];
                                    printf("Enter Student ID: ");
                                    scanf("%s", staff_student_name);
                                    view_specific_data("issued.txt",2,staff_student_name);
                                    printf("view borrowing history\n");
                                    break;
                                }
                                break;
                            }
                            case 5: {
                                printf("------------Exit---------------");
                                exit_flag = 1;
                                break;
                            }
                        }
                    } while (exit_flag == 0);
                }
                break;
            }
            case 4: {
                filename = "department_head_accounts.txt";
                if (login(filename, &exit_flag)) {
                    do{
                        printf("\n---------------------Department Head Menu-------------------\n Welcome Back %s!\n Please Choose Which Task You Would Like:\n 1. View Equipment Inventory\n 2. View Borrowing Logs \n 3. Approve or Reject Student Request \n 4. Generate Reports\n 5. Exit \n Enter The Number Accordingly: ",staff_student_name);
                        scanf("%d", &task);
                        switch (task) {
                            case 1: {
                                response=0;
                                while (response == 0) {
                                    printf("------------View Equipment Inventory---------------\n");
                                    view("inventory_summary.txt");
                                    printf("Are You Done Viewing The Inventory?  1. Yes \n Enter The Number Accordingly: ");
                                    scanf("%d", &response);
                                    while (response != 1 ) {
                                        printf("The Number Entered Is Invalid Try Again \nEnter Your Choice:");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 2: {
                                response=0;
                                while (response == 0) {
                                    printf("------------View Borrowing Logs---------------");
                                    view("issued.txt");
                                    printf("Are You Done Viewing The Borrowing Logs?  1. Yes \n Enter The Number Accordingly: ");
                                    scanf("%d", &response);
                                    while (response != 1 ) {
                                        printf("The Number Entered Is Invalid Try Again \nEnter Your Choice:");
                                        scanf("%d", &response);
                                    }
                                }
                                break;
                            }
                            case 3: {
                                int response = 1,num= (int)sizeof("issued.txt");
                                while (response == 1) {
                                    printf("------------Approve or Reject Student Request---------------\n");
                                    int rowCount;
                                    char*** request_data = getData("requests.txt", &rowCount);
                                    if (!request_data || rowCount == 0) {
                                        printf("No pending requests found!\n");
                                        break;
                                    }

                                    int pending_processed = 0;

                                    for (int i = 0; i < rowCount; i++) {
                                        char* status = request_data[i][5];
                                        if (strcmp(status, "pending") == 0) {
                                            printf("\n---------------------------------------------------------------- \n [REQUEST NUMBER:%s] \n Student ID: %s \n Equipment ID: %s \n Category: %s \n Would You Like To Approve This Request? \n 1. Yes \n 2.No \n Enter The Number Accordingly: ",request_data[i][0], request_data[i][1], request_data[i][2], request_data[i][3]);

                                            int Newstatus;
                                            scanf("%d", &Newstatus);

                                            while (Newstatus != 1 && Newstatus != 2) {
                                                printf("Invalid input. Try again:\n");
                                                scanf("%d", &Newstatus);
                                            }

                                            int staffCount;
                                            char*** staff_data = getData("staff_personal.txt", &staffCount);
                                            char* staff_id = NULL;
                                            for (int j = 0; j < staffCount; j++) {
                                                if (strcmp(staff_data[j][1], staff_student_name) == 0) {
                                                    staff_id = staff_data[j][0];
                                                    break;
                                                }
                                            }

                                            if (Newstatus == 1) {
                                                int inventoryCount;
                                                char*** inventory_data = getData("inventory_summary.txt", &inventoryCount);

                                                int available = 0, in_use = 0;
                                                for (int j = 0; j < inventoryCount; j++) {
                                                    if (strcmp(inventory_data[j][0], request_data[i][3]) == 0) {
                                                        available = atoi(inventory_data[j][2]);
                                                        in_use = atoi(inventory_data[j][3]);
                                                        available -= 1;
                                                        in_use += 1;
                                                        break;
                                                    }
                                                }

                                                char available_str[20], in_use_str[20];
                                                sprintf(available_str, "%d", available);
                                                sprintf(in_use_str, "%d", in_use);

                                                update_data("inventory_summary.txt", request_data[i][3], 2, available_str);
                                                update_data("inventory_summary.txt", request_data[i][3], 3, in_use_str);

                                                int equipCount;
                                                char*** equipment_data = getData("Equipment Master List.txt", &equipCount);
                                                char condition[50] = "-";
                                                for (int j = 0; j < equipCount; j++) {
                                                    if (strcmp(equipment_data[j][0], request_data[i][2]) == 0) {
                                                        strcpy(condition, equipment_data[j][4]);
                                                        break;
                                                    }
                                                }

                                                time_t t = time(NULL);
                                                struct tm tm = *localtime(&t);
                                                char date[11], return_date[11];
                                                strftime(date, sizeof(date), "%Y-%m-%d", &tm);

                                                char code[10];
                                                sprintf(code, "T1%03d", num);
                                                num =num + 1;

                                                printf("When Should The Equipment Be Returned? (YYYY-MM-DD): ");
                                                scanf("%s", return_date);

                                                const char *SD[] = {
                                                    code,                   // transaction_id
                                                    request_data[i][2],    // equipment_id
                                                    request_data[i][1],    // student_id
                                                    staff_id,              // issued_by
                                                    date,                  // date_out
                                                    return_date,           // due_date
                                                    "-",                   // date_returned
                                                    condition              // condition_out
                                                };
                                                int SD_length = sizeof(SD) / sizeof(SD[0]);
                                                Add_data("issued.txt", SD, SD_length);

                                                update_data("requests.txt", request_data[i][0], 5, "approved");
                                                update_data("requests.txt", request_data[i][0], 6, staff_id);
                                                printf("Request Number %s Has Been Approved Successfully!\n", request_data[i][0]);

                                            } else if (Newstatus == 2) {
                                                update_data("requests.txt", request_data[i][0], 5, "rejected");
                                                update_data("requests.txt", request_data[i][0], 6, staff_id);
                                                update_data("Equipment Master List.txt", request_data[i][2], 5, "available");
                                                printf("Request Number %s Has Been Rejected Successfully!\n", request_data[i][0]);
                                            }

                                            pending_processed = 1;
                                            break;
                                        }
                                    }

                                    if (!pending_processed) {
                                        printf("-------------------------------------------------------- \n No More Pending Requests \n");
                                        response = 0;
                                    } else {
                                        printf("\nDo you want to process more requests? (1 for Yes, 0 for No): ");
                                        scanf("%d", &response);
                                    }

                                    freeData(request_data, rowCount);
                                }
                                break;}
                            case 4: {
                                response=1;
                                while (response == 1) {
                                    printf("------------Generate Reports---------------\n 1. Borrowing Activity \n 2. Maintenance Status \n Enter The Number Accordingly: ");
                                    scanf("%d", &task);
                                    while (task != 1 && task != 2) {
                                        printf("Invalid input. Try again:\n");
                                        scanf("%d", &task);
                                    }
                                     if (task == 1) {
                                        printf("------------Generate Reports--> Borrowing Activity------------");
                                        view("issued.txt");
                                    }else if (task == 2) {
                                        printf("------------Generate Reports--> Maintenance Status------------");
                                        printf("\n--------Excellent Status------");
                                        view_specific_data("Equipment Master List.txt",4, "Excellent");
                                        printf("\n--------Good Status------");
                                        view_specific_data("Equipment Master List.txt",4, "Good");
                                        printf("\n--------Fair Status------");
                                        view_specific_data("Equipment Master List.txt",4, "Fair");
                                        printf("\n--------Poor Status------");
                                        view_specific_data("Equipment Master List.txt",4, "Poor");
                                        printf("\n--------New Status------");
                                        view_specific_data("Equipment Master List.txt",4, "New");
                                    }

                                    printf("Would you Like To See Other Reports?\n 1. Yes\n 2. No \n Enter Your Number Accordingly: ");
                                    scanf("%d", &response);
                                    while (response != 1 && response != 2) {
                                        printf("Invalid input. Try again:\n");
                                        scanf("%d", &response);
                                    }


                                }break;
                            }
                            case 5: {
                                printf("------------Exit---------------");
                                exit_flag = 1;
                                break;
                            }
                        }
                    }while (exit_flag == 0);
                }
                break;
            }
            case 5: {
                printf("------------Exit---------------");
                Exit=0;
                break;
            }

        }
        while (choice < 1 || choice > 5) {
            printf("!!!!!!!!!!! The Number Entered Is Invalid Try Again!!!!!!!!!!! \n");
            choice =1;
        }
    } while (Exit ==1);
    return 0;
}