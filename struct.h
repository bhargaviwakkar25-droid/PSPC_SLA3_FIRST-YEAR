#define MAX 20

typedef struct { int id; char name[50]; int age; char problem[100]; } Patient;
typedef struct { int apptId, patientId; char doctor[50], time[20]; } Appointment;
typedef struct { int bedId, isOccupied, patientId; } Bed;
typedef struct { char group[5]; int units; } Blood;
typedef struct { char item[30]; int qty; } Supply;
typedef struct { int patientId; float amount; char status[20]; } Bill;

Patient patients[MAX];
Appointment appointments[MAX];
Bed beds[5];
Blood blood[4];
Supply supply[3];
Bill bills[MAX];
int tp, ta, tb;
