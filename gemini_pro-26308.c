//GEMINI-pro DATASET v1.0 Category: Appointment Scheduler ; Style: Ada Lovelace
// Ada Lovelace's Appointment Scheduler

// Constants
#define MAX_APPOINTMENTS 10
#define MAX_APPOINTMENT_DESCRIPTION 100
#define MAX_APPOINTMENT_TIME 20

// Data types
typedef struct {
  char description[MAX_APPOINTMENT_DESCRIPTION];
  char time[MAX_APPOINTMENT_TIME];
} Appointment;

typedef struct {
  Appointment appointments[MAX_APPOINTMENTS];
  int num_appointments;
} Calendar;

// Function prototypes
void add_appointment(Calendar *calendar, Appointment *appointment);
void print_calendar(Calendar *calendar);

// Main function
int main() {
  // Create a calendar
  Calendar calendar;
  calendar.num_appointments = 0;

  // Add some appointments
  Appointment appointment1 = {"Meeting with the Queen", "10:00 AM"};
  add_appointment(&calendar, &appointment1);

  Appointment appointment2 = {"Tea with the Duchess", "3:00 PM"};
  add_appointment(&calendar, &appointment2);

  // Print the calendar
  print_calendar(&calendar);

  return 0;
}

// Function to add an appointment to a calendar
void add_appointment(Calendar *calendar, Appointment *appointment) {
  // Check if the calendar is full
  if (calendar->num_appointments >= MAX_APPOINTMENTS) {
    printf("Error: Calendar is full.\n");
    return;
  }

  // Add the appointment to the calendar
  calendar->appointments[calendar->num_appointments++] = *appointment;
}

// Function to print a calendar
void print_calendar(Calendar *calendar) {
  // Print the header
  printf("My Appointments\n");
  printf("===============\n");

  // Print the appointments
  for (int i = 0; i < calendar->num_appointments; i++) {
    printf("%s - %s\n", calendar->appointments[i].time, calendar->appointments[i].description);
  }
}