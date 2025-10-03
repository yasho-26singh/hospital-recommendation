


#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Patient {
    char name[50];
    int age;
    char symptoms[200];
    char predictedDisease[50];
    char medicine[100];
    char doctor[100];
    char tips[200];
    int severityLevel;
    int riskScore;
};

void showSymptoms() {
    printf("Select symptoms (enter numbers separated by space):\n");
    printf("1. Chest Pain\n");
    printf("2. Shortness of Breath\n");
    printf("3. Irregular Heartbeat\n");
    printf("4. Fatigue\n");
    printf("5. Swelling in Legs\n");
    printf("6. High Blood Pressure\n");
    printf("7. Dizziness\n");
    printf("Example: 1 2 4\n");
}

void inputSymptoms(struct Patient *p) {
    int choices[10], n, i;
    char allSymptoms[200] = "";
    
    printf("\nEnter your name: ");
    scanf(" %[^\n]", p->name);
    printf("Enter your age: ");
    scanf("%d", &p->age);
    
    showSymptoms();
    printf("Enter number of symptoms: ");
    scanf("%d", &n);
    printf("Enter your symptom numbers: ");
    for (i = 0; i < n; i++) {
        scanf("%d", &choices[i]);
    }

    for (i = 0; i < n; i++) {
        switch (choices[i]) {
            case 1: strcat(allSymptoms, "Chest Pain, "); break;
            case 2: strcat(allSymptoms, "Shortness of Breath, "); break;
            case 3: strcat(allSymptoms, "Irregular Heartbeat, "); break;
            case 4: strcat(allSymptoms, "Fatigue, "); break;
            case 5: strcat(allSymptoms, "Swelling in Legs, "); break;
            case 6: strcat(allSymptoms, "High Blood Pressure, "); break;
            case 7: strcat(allSymptoms, "Dizziness, "); break;
            default: break;
        }
    }

    strcpy(p->symptoms, allSymptoms);
}

void predictDisease(struct Patient *p) {
    if (strstr(p->symptoms, "Chest Pain") && strstr(p->symptoms, "Shortness of Breath")) {
        strcpy(p->predictedDisease, "Coronary Artery Disease");
        strcpy(p->medicine, "Aspirin, Atorvastatin, Nitroglycerin");
        strcpy(p->doctor, "Dr. Arjun Mehta (Cardiologist)");
        strcpy(p->tips, "Low-fat diet, regular exercise, quit smoking");
        p->severityLevel = 3;
        p->riskScore = 8;
    } else if (strstr(p->symptoms, "Irregular Heartbeat")) {
        strcpy(p->predictedDisease, "Arrhythmia");
        strcpy(p->medicine, "Beta Blockers, Amiodarone, Calcium channel blockers");
        strcpy(p->doctor, "Dr. Seema Roy (Electrophysiologist)");
        strcpy(p->tips, "Avoid caffeine, avoid alcohol, reduce stress");
        p->severityLevel = 2;
        p->riskScore = 6;
    } else if (strstr(p->symptoms, "Swelling in Legs") || strstr(p->symptoms, "Fatigue")) {
        strcpy(p->predictedDisease, "Congestive Heart Failure");
        strcpy(p->medicine, "Diuretics, ACE Inhibitors, Digoxin");
        strcpy(p->doctor, "Dr. Vivek Sharma (Heart Failure Specialist)");
        strcpy(p->tips, "Limit salt, control fluid intake, daily weight check");
        p->severityLevel = 3;
        p->riskScore = 9;
    } else if (strstr(p->symptoms, "High Blood Pressure")) {
        strcpy(p->predictedDisease, "Hypertension");
        strcpy(p->medicine, "Amlodipine, Losartan, Hydrochlorothiazide");
        strcpy(p->doctor, "Dr. Neha Gupta (Hypertension Specialist)");
        strcpy(p->tips, "Reduce salt, monitor BP, regular walks");
        p->severityLevel = 2;
        p->riskScore = 7;
    } else if (strstr(p->symptoms, "Dizziness") && strstr(p->symptoms, "Fatigue")) {
        strcpy(p->predictedDisease, "Bradycardia");
        strcpy(p->medicine, "Atropine, Pacemaker (if needed)");
        strcpy(p->doctor, "Dr. Anil Kapoor (Cardiac Electrophysiologist)");
        strcpy(p->tips, "Avoid strenuous activity, regular monitoring");
        p->severityLevel = 2;
        p->riskScore = 5;
    } else {
        strcpy(p->predictedDisease, "General Fatigue");
        strcpy(p->medicine, "Multivitamins, Rest");
        strcpy(p->doctor, "Dr. Ravi Sharma (General Physician)");
        strcpy(p->tips, "Balanced diet, proper sleep, stress control");
        p->severityLevel = 1;
        p->riskScore = 2;
    }
}

void displayReport(struct Patient p) {
    printf("\n================ CardioCare Report ================\n");
    printf("Name: %s\n", p.name);
    printf("Age: %d\n", p.age);
    printf("Symptoms: %s\n", p.symptoms);
    printf("Predicted Disease: %s\n", p.predictedDisease);
    printf("Recommended Medicine: %s\n", p.medicine);
    printf("Recommended Doctor: %s\n", p.doctor);
    printf("Health Tips: %s\n", p.tips);
    printf("Severity Level (1 - Not bad ,2 - Mild, 3 - Severe): %d\n", p.severityLevel);
    printf("Risk Score (1-10): %d\n", p.riskScore);
    printf("====================================================\n");
}

void saveToFile(struct Patient p) {
    FILE *fp = fopen("patients_db.txt", "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(fp, "%s,%d,%s,%s,%s,%s,%s,%d,%d\n",
        p.name, p.age, p.symptoms, p.predictedDisease,
        p.medicine, p.doctor, p.tips, p.severityLevel, p.riskScore);
    fclose(fp);
    printf("✅ Patient record saved to database.\n");
}

void viewDatabase() {
    FILE *fp = fopen("patients_db.txt", "r");
    if (fp == NULL) {
        printf("No database found.\n");
        return;
    }

    char line[500];
    printf("\n========= Patient Database =========\n");
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    printf("====================================\n");
    fclose(fp);
}

void searchByName() {
    FILE *fp = fopen("patients_db.txt", "r");
    if (fp == NULL) {
        printf("Database not found.\n");
        return;
    }

    char target[50], line[500];
    int found = 0;

    printf("Enter patient name to search: ");
    scanf(" %[^\n]", target);

    printf("\n====== Search Results for '%s' ======\n", target);
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, target)) {
            printf("%s", line);
            found = 1;
        }
    }
    if (!found) {
        printf("No records found for '%s'.\n", target);
    }
    printf("====================================\n");
    fclose(fp);
}

void exportToCSV() {
    FILE *in = fopen("patients_db.txt", "r");
    FILE *out = fopen("patients_export.csv", "w");
    if (in == NULL || out == NULL) {
        printf("Error accessing files.\n");
        return;
    }

    fprintf(out, "Name,Age,Symptoms,Disease,Medicine,Doctor,Tips,Severity,RiskScore\n");
    char line[500];
    while (fgets(line, sizeof(line), in)) {
        fprintf(out, "%s", line);
    }

    fclose(in);
    fclose(out);
    printf("✅ Exported to patients_export.csv\n");
}

void menu() {
    int choice;
    struct Patient patient;

    do {
        printf("\n======= CardioCare Menu =======\n");
        printf("1. New Diagnosis\n");
        printf("2. View Patient Database\n");
        printf("3. Search Patient by Name\n");
        printf("4. Export Database to CSV\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                inputSymptoms(&patient);
                predictDisease(&patient);
                displayReport(patient);
                saveToFile(patient);
                break;
            case 2:
                viewDatabase();
                break;
            case 3:
                searchByName();
                break;
            case 4:
                exportToCSV();
                break;
            case 5:
                printf("Thank you for using CardioCare.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
}

int main() {
    menu();
    return 0;
}