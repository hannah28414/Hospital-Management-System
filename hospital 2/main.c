#include <stdio.h>
#include <string.h>

#define MAX_PATIENTS 100
#define MAX_FIELDS 11      // Added one more field for ID
#define MAX_FIELD_LENGTH 50

// Field Indexes
#define PATIENT_ID 0       // New field for Patient ID
#define PATIENT_NUMBER 1
#define NAME 2
#define TYPE 3
#define SERVICE 4
#define ADDRESS 5
#define AGE 6
#define SEX 7
#define BLOOD_TYPE 8
#define DISEASE 9
#define SPECIALIST_ROOM 10

// 2D array to store patient records
char patients[MAX_PATIENTS][MAX_FIELDS][MAX_FIELD_LENGTH];
int patient_count = 0;
int last_id = 1000;  // Starting ID number

// Blood bank inventory
char *blood_types[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
int blood_type_inventory[] = {10, 5, 10, 5, 8, 3, 15, 7};
int NUM_BLOOD_TYPES = 8;

// Input validation functions remain the same
int is_valid_string(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (!((str[i] >= 'a' && str[i] <= 'z') ||
              (str[i] >= 'A' && str[i] <= 'Z') ||
              str[i] == ' ')) {
            return 0;
        }
        i++;
    }
    return 1;
}

int is_valid_integer(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            return 0;
        }
        i++;
    }
    return 1;
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Input handling functions remain the same
void safe_string_input(char *prompt, char *buffer, int max_length) {
    char temp[256];
    while (1) {
        printf("%s", prompt);
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            continue;
        }
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) == 0) {
            printf("Input cannot be empty. Please try again.\n");
            continue;
        }
        if (!is_valid_string(temp)) {
            printf("Error: Input must contain only alphabetic characters and spaces.\n");
            continue;
        }
        strncpy(buffer, temp, max_length);
        buffer[max_length - 1] = '\0';
        break;
    }
}

int safe_int_input(char *prompt) {
    char temp[256];
    while (1) {
        printf("%s", prompt);
        if (fgets(temp, sizeof(temp), stdin) == NULL) {
            printf("Input error. Please try again.\n");
            continue;
        }
        temp[strcspn(temp, "\n")] = 0;
        if (!is_valid_integer(temp)) {
            printf("Error: Input must be a valid integer.\n");
            continue;
        }
        return atoi(temp);
    }
}

char safe_sex_input() {
    char sex;
    while (1) {
        printf("Enter Sex (M/F): ");
        if (scanf(" %c", &sex) != 1) {
            clear_input_buffer();
            printf("Invalid input. Please enter M or F.\n");
            continue;
        }
        clear_input_buffer();
        if (sex == 'M' || sex == 'F') {
            return sex;
        }
        printf("Error: Invalid sex. Please enter 'M' or 'F'.\n");
    }
}

// Generate unique ID
int generate_patient_id() {
    return ++last_id;
}

// Add Patient Function
void Add_patient() {
    if (patient_count >= MAX_PATIENTS) {
        printf("Hospital is full. Cannot add more patients.\n");
        return;
    }

    // Generate patient ID
    int id = generate_patient_id();
    sprintf(patients[patient_count][PATIENT_ID], "ID%d", id);

    // Generate patient number
    sprintf(patients[patient_count][PATIENT_NUMBER], "%d", patient_count + 1);

    printf("\nNew Patient ID: %s\n", patients[patient_count][PATIENT_ID]);

    // Input patient details
    safe_string_input("Enter Patient Name: ", patients[patient_count][NAME], MAX_FIELD_LENGTH);

    printf("Select Patient Type:\n");
    printf("1. Ordinary\n");
    printf("2. Emergency\n");
    int type_choice = safe_int_input("Enter choice (1-2): ");

    strcpy(patients[patient_count][TYPE], type_choice == 2 ? "Emergency" : "Ordinary");

    safe_string_input("Enter Service Name: ", patients[patient_count][SERVICE], MAX_FIELD_LENGTH);
    safe_string_input("Enter Address: ", patients[patient_count][ADDRESS], MAX_FIELD_LENGTH);

    int age = safe_int_input("Enter Age: ");
    sprintf(patients[patient_count][AGE], "%d", age);

    char sex = safe_sex_input();
    sprintf(patients[patient_count][SEX], "%c", sex);

    printf("Available Blood Types:\n");
    for (int i = 0; i < NUM_BLOOD_TYPES; i++) {
        printf("%d. %s\n", i+1, blood_types[i]);
    }
    int blood_choice = safe_int_input("Enter Blood Type (1-8): ");

    if (blood_choice > 0 && blood_choice <= NUM_BLOOD_TYPES) {
        strcpy(patients[patient_count][BLOOD_TYPE], blood_types[blood_choice - 1]);
    } else {
        strcpy(patients[patient_count][BLOOD_TYPE], "O+");
        printf("Invalid choice. Defaulting to O+.\n");
    }

    safe_string_input("Enter Disease Description: ", patients[patient_count][DISEASE], MAX_FIELD_LENGTH);

    int room = safe_int_input("Enter Specialist Room Number: ");
    sprintf(patients[patient_count][SPECIALIST_ROOM], "%d", room);

    patient_count++;
    printf("\nPatient added successfully.\n");
    printf("Patient ID: %s\n", patients[patient_count-1][PATIENT_ID]);
    printf("Patient Number: %s\n", patients[patient_count-1][PATIENT_NUMBER]);
}

// Edit Patient Function
void Edit_patient() {
    if (patient_count == 0) {
        printf("No patients to edit.\n");
        return;
    }

    char temp[MAX_FIELD_LENGTH];
    printf("Enter Patient ID (e.g., ID1001): ");
    scanf("%s", temp);
    clear_input_buffer();

    // Find patient
    int found = 0;
    for (int i = 0; i < patient_count; i++) {
        if (strcmp(patients[i][PATIENT_ID], temp) == 0) {
            found = 1;
            printf("\nEditing Patient %s\n", patients[i][PATIENT_ID]);

            char prompt[256];

            sprintf(prompt, "Enter New Name (Current: %s): ", patients[i][NAME]);
            safe_string_input(prompt, patients[i][NAME], MAX_FIELD_LENGTH);

            sprintf(prompt, "Enter New Service Name (Current: %s): ", patients[i][SERVICE]);
            safe_string_input(prompt, patients[i][SERVICE], MAX_FIELD_LENGTH);

            sprintf(prompt, "Enter New Address (Current: %s): ", patients[i][ADDRESS]);
            safe_string_input(prompt, patients[i][ADDRESS], MAX_FIELD_LENGTH);

            sprintf(prompt, "Enter New Age (Current: %s): ", patients[i][AGE]);
            int age = safe_int_input(prompt);
            sprintf(patients[i][AGE], "%d", age);

            sprintf(patients[i][SEX], "%c", safe_sex_input());

            sprintf(prompt, "Enter New Disease Description (Current: %s): ", patients[i][DISEASE]);
            safe_string_input(prompt, patients[i][DISEASE], MAX_FIELD_LENGTH);

            sprintf(prompt, "Enter New Specialist Room Number (Current: %s): ", patients[i][SPECIALIST_ROOM]);
            int room = safe_int_input(prompt);
            sprintf(patients[i][SPECIALIST_ROOM], "%d", room);

            printf("Patient record updated successfully.\n");
            break;
        }
    }

    if (!found) {
        printf("Patient ID not found.\n");
    }
}

// List Patients Function
void List_patients() {
    if (patient_count == 0) {
        printf("No patients to display.\n");
        return;
    }

    printf("\n--- Patient Records ---\n");
    for (int i = 0; i < patient_count; i++) {
        printf("\nPatient ID: %s\n", patients[i][PATIENT_ID]);
        printf("Patient Number: %s\n", patients[i][PATIENT_NUMBER]);
        printf("Name: %s\n", patients[i][NAME]);
        printf("Type: %s\n", patients[i][TYPE]);
        printf("Service: %s\n", patients[i][SERVICE]);
        printf("Address: %s\n", patients[i][ADDRESS]);
        printf("Age: %s\n", patients[i][AGE]);
        printf("Sex: %s\n", patients[i][SEX]);
        printf("Blood Type: %s\n", patients[i][BLOOD_TYPE]);
        printf("Disease: %s\n", patients[i][DISEASE]);
        printf("Specialist Room: %s\n", patients[i][SPECIALIST_ROOM]);
        printf("------------------------\n");
    }
}

// List Blood Types Function
void List_blood_types() {
    printf("\n--- Blood Bank Inventory ---\n");
    for (int i = 0; i < NUM_BLOOD_TYPES; i++) {
        printf("%s: %d units\n", blood_types[i], blood_type_inventory[i]);
    }
}

// Delete Patient Function
void Delete_patient() {
    if (patient_count == 0) {
        printf("No patients to delete.\n");
        return;
    }

    char temp[MAX_FIELD_LENGTH];
    printf("Enter Patient ID to delete (e.g., ID1001): ");
    scanf("%s", temp);
    clear_input_buffer();

    // Find and delete patient
    int found = 0;
    for (int i = 0; i < patient_count; i++) {
        if (strcmp(patients[i][PATIENT_ID], temp) == 0) {
            found = 1;
            // Shift remaining patients
            for (int j = i; j < patient_count - 1; j++) {
                for (int k = 0; k < MAX_FIELDS; k++) {
                    strcpy(patients[j][k], patients[j+1][k]);
                }
            }
            patient_count--;
            printf("Patient with ID %s deleted successfully.\n", temp);
            break;
        }
    }

    if (!found) {
        printf("Patient ID not found.\n");
    }
}

// Main Menu Function
void display_menu() {
    printf("\n--- Hospital Management System ---\n");
    printf("1. Add Patient\n");
    printf("2. Edit Patient\n");
    printf("3. List Patients\n");
    printf("4. List Blood Types\n");
    printf("5. Delete Patient\n");
    printf("6. Exit\n");
}

// Main Function
int main() {
    while (1) {
        display_menu();
        int choice = safe_int_input("Enter your choice (1-6): ");

        switch (choice) {
            case 1:
                Add_patient();
                break;
            case 2:
                Edit_patient();
                break;
            case 3:
                List_patients();
                break;
            case 4:
                List_blood_types();
                break;
            case 5:
                Delete_patient();
                break;
            case 6:
                printf("Exiting Hospital Management System.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
