#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATIENTS 100
#define MAX_APPOINTMENTS 100
#define MAX_REPORTS 50

// Patient Report Structure
typedef struct {
    char date[20];
    float temperature;
    int heartRate;
    int bloodPressure;
    char diagnosis[100];
    char prescription[100];
    char notes[200];
} Report;

// Patient Structure
typedef struct {
    int patientID;
    char name[50];
    char password[20];
    int age;
    char gender[10];
    int reportCount;
    Report reports[MAX_REPORTS];
} Patient;

// Appointment Structure
typedef struct {
    int appointmentID;
    int patientID;
    char patientName[50];
    char doctor[50];
    char date[20];
    int checked; // 0 = pending, 1 = done
} Appointment;

Patient patients[MAX_PATIENTS];
Appointment appointments[MAX_APPOINTMENTS];
int patientCount = 0;
int appointmentCount = 0;

// Random vitals
float randomTemperature() { return 97 + rand()%8 + (rand()%10)/10.0; } // 97-104
int randomHeartRate() { return 55 + rand()%60; } // 55-115 bpm
int randomBloodPressure() { return 75 + rand()%60; } // 75-135 mmHg

// File operations
void loadPatients() {
    FILE *fp = fopen("patients.dat","rb");
    if(fp){
        fread(&patientCount,sizeof(int),1,fp);
        fread(patients,sizeof(Patient),patientCount,fp);
        fclose(fp);
    }
}

void savePatients() {
    FILE *fp = fopen("patients.dat","wb");
    if(fp){
        fwrite(&patientCount,sizeof(int),1,fp);
        fwrite(patients,sizeof(Patient),patientCount,fp);
        fclose(fp);
    }
}

void loadAppointments() {
    FILE *fp = fopen("appointments.dat","rb");
    if(fp){
        fread(&appointmentCount,sizeof(int),1,fp);
        fread(appointments,sizeof(Appointment),appointmentCount,fp);
        fclose(fp);
    }
}

void saveAppointments() {
    FILE *fp = fopen("appointments.dat","wb");
    if(fp){
        fwrite(&appointmentCount,sizeof(int),1,fp);
        fwrite(appointments,sizeof(Appointment),appointmentCount,fp);
        fclose(fp);
    }
}

// Patient Registration
void patientRegister() {
    if(patientCount >= MAX_PATIENTS){ printf("Patient limit reached!\n"); return; }
    Patient p;
    p.patientID = patientCount+1;
    printf("Enter Name: "); getchar(); fgets(p.name,50,stdin); p.name[strcspn(p.name,"\n")] = 0;
    printf("Enter Age: "); scanf("%d",&p.age);
    printf("Enter Gender: "); getchar(); fgets(p.gender,10,stdin); p.gender[strcspn(p.gender,"\n")]=0;
    printf("Set Password: "); fgets(p.password,20,stdin); p.password[strcspn(p.password,"\n")]=0;
    p.reportCount=0;
    patients[patientCount++] = p;
    savePatients();
    printf("Registration successful! Your Patient ID: %d\n", p.patientID);
}

// Patient Login
int patientLogin() {
    int id; char pwd[20]; 
    printf("Enter Patient ID: "); scanf("%d",&id);
    printf("Enter Password: "); scanf("%s",pwd);
    for(int i=0;i<patientCount;i++){
        if(patients[i].patientID == id && strcmp(patients[i].password,pwd)==0){
            return i; // return index of patient
        }
    }
    return -1;
}

// Book Appointment
void bookAppointment(int patientIndex) {
    if(appointmentCount >= MAX_APPOINTMENTS){ printf("Appointment limit reached!\n"); return; }
    Appointment a;
    a.appointmentID = appointmentCount+1;
    a.patientID = patients[patientIndex].patientID;
    strcpy(a.patientName,patients[patientIndex].name);
    printf("Assign Doctor: "); getchar(); fgets(a.doctor,50,stdin); a.doctor[strcspn(a.doctor,"\n")]=0;
    printf("Enter Appointment Date/Time (DD/MM HH:MM): "); fgets(a.date,20,stdin); a.date[strcspn(a.date,"\n")]=0;
    a.checked = 0;
    appointments[appointmentCount++] = a;
    saveAppointments();
    printf("Appointment booked successfully! ID: %d\n", a.appointmentID);
}

// View Patient Reports
void viewPatientReports(int patientIndex) {
    if(patients[patientIndex].reportCount==0){ printf("No reports yet!\n"); return; }
    printf("\n===== Your Past Reports =====\n");
    for(int i=0;i<patients[patientIndex].reportCount;i++){
        Report r = patients[patientIndex].reports[i];
        printf("\nDate: %s\nTemperature: %.1f°F\nHeart Rate: %d bpm\nBP: %d mmHg\nDiagnosis: %s\nPrescription: %s\nNotes: %s\n",
            r.date,r.temperature,r.heartRate,r.bloodPressure,r.diagnosis,r.prescription,r.notes);
        if(r.temperature>100) printf("High Fever Alert!\n");
        if(r.heartRate<60 || r.heartRate>100) printf("Abnormal Heart Rate!\n");
        if(r.bloodPressure<80 || r.bloodPressure>120) printf("Abnormal Blood Pressure!\n");
        printf("-------------------------\n");
    }
}

// Admin Login
int adminLogin() {
    char username[20],password[20];
    printf("Enter Admin Username: "); scanf("%s",username);
    printf("Enter Admin Password: "); scanf("%s",password);
    if(strcmp(username,"admin")==0 && strcmp(password,"1984")==0) return 1;
    return 0;
}

// Admin Dashboard - Check Appointments & Add Reports
void adminDashboard() {
    int choice;
    do{
        printf("\n===== Admin Dashboard =====\n");
        printf("1. View All Appointments\n2. Enter Checkup Reports\n3. Exit\nEnter Choice: ");
        scanf("%d",&choice);
        if(choice==1){
            if(appointmentCount==0){ printf("No appointments.\n"); continue; }
            printf("\nAppointments List:\n");
            for(int i=0;i<appointmentCount;i++){
                Appointment a = appointments[i];
                printf("ID:%d Patient:%s Doctor:%s Date:%s Status:%s\n",a.appointmentID,a.patientName,a.doctor,a.date,a.checked?"Done":"Pending");
            }
        }
        else if(choice==2){
            int appID,found=0;
            printf("Enter Appointment ID to enter report: "); scanf("%d",&appID);
            for(int i=0;i<appointmentCount;i++){
                if(appointments[i].appointmentID == appID){
                    found=1;
                    if(appointments[i].checked){ printf("Report already entered!\n"); break; }
                    int pid = appointments[i].patientID;
                    // Find patient index
                    int pIndex=-1;
                    for(int j=0;j<patientCount;j++){ if(patients[j].patientID==pid){ pIndex=j; break; } }
                    if(pIndex==-1){ printf("Patient not found!\n"); break; }
                    Report r;
                    strcpy(r.date,appointments[i].date);
                    r.temperature = randomTemperature();
                    r.heartRate = randomHeartRate();
                    r.bloodPressure = randomBloodPressure();
                    printf("Enter Diagnosis: "); getchar(); fgets(r.diagnosis,100,stdin); r.diagnosis[strcspn(r.diagnosis,"\n")]=0;
                    printf("Enter Prescription: "); fgets(r.prescription,100,stdin); r.prescription[strcspn(r.prescription,"\n")]=0;
                    printf("Enter Notes: "); fgets(r.notes,200,stdin); r.notes[strcspn(r.notes,"\n")]=0;
                    patients[pIndex].reports[patients[pIndex].reportCount++] = r;
                    appointments[i].checked = 1;
                    savePatients(); saveAppointments();
                    printf("Report saved successfully!\n");
                    break;
                }
            }
            if(!found) printf("Appointment ID not found!\n");
        }
    }while(choice!=3);
}

// Patient Menu
void patientMenu(int patientIndex){
    int choice;
    do{
        printf("\n===== Patient Menu =====\n");
        printf("1. Book Appointment\n2. View Past Reports\n3. Logout\nEnter Choice: ");
        scanf("%d",&choice);
        if(choice==1) bookAppointment(patientIndex);
        else if(choice==2) viewPatientReports(patientIndex);
    }while(choice!=3);
}

// Main Menu
void mainMenu(){
    int choice;
    loadPatients(); loadAppointments();
    do{
        printf("\n===== Hospital Management System =====\n");
        printf("1. Patient Register\n2. Patient Login\n3. Admin Login\n4. Exit\nEnter Choice: ");
        scanf("%d",&choice);
        if(choice==1) patientRegister();
        else if(choice==2){
            int pIndex = patientLogin();
            if(pIndex>=0){ printf("Login Successful!\n"); patientMenu(pIndex); }
            else printf("Invalid ID or Password.\n");
        }
        else if(choice==3){
            if(adminLogin()){ printf("Admin Login Successful!\n"); adminDashboard(); }
            else printf("Invalid Admin Credentials.\n");
        }
    }while(choice!=4);
}

int main(){
    srand(time(0));
    mainMenu();
    return 0;
}
