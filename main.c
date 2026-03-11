/*
  Maiorescu Maria - Computer Science 1 - PP - semester II - 2026
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Tariff {
  char color[10];
  float tax;
};

struct Parking {
  char *licensePlate;
  char *street;
  struct Tariff zone;
  int time;
  float tax;
};

int nrZones;
struct Tariff zones[10];

int nrParkings = 0;
struct Parking history[100];

void addZone(char *color, float tax) {
  strcpy(zones[nrZones].color, color);
  zones[nrZones].tax = tax;
  nrZones++;
}

void initZones() {
  nrZones = 0;
  addZone("Yellow", 1);
  addZone("Red", 1.5);
  addZone("Green", 2);
}

void clearScreen() {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

void waitForEnter() {
  char a;
  printf("\nPress Enter ...");
  getchar();
  scanf("%c", &a);
}

char *inputText(char *message) {
  printf("%s", message);

  char buffer[100];
  if (scanf(" %99[^\n]", buffer) != 1) {
    buffer[0] = '\0';
  }

  char *ret;
  ret = (char *)malloc(strlen(buffer) + 1);
  strcpy(ret, buffer);

  return ret;
}

int selectZone() {
  int zone;
  char valid;

  do {
    printf("Select zone:\n");

    for (int i = 0; i < nrZones; i++) {
      printf("\t%d: %s zone: %0.1f RON/h\n", i + 1, zones[i].color,zones[i].tax);
    }
    printf("Zone: ");

    scanf("%d", &zone);
    valid = (zone >= 1) && (zone <= nrZones);

    if (!valid) {
      printf("Please enter a valid zone between 1 and %d!", nrZones);
      waitForEnter();
    }

  } while (!valid);

  return zone - 1;
}

int inputTime() {
  int hours;

  printf("Please enter the time (in hours): ");
  scanf("%d", &hours);

  return hours;
}

void payment() {
  clearScreen();

  printf("Pay your parking\n");
  printf("----------------\n");

  // input
  char *plate = inputText("Enter your license plate: ");
  char *street = inputText("Street name: ");
  int zone = selectZone();
  int hours = inputTime();

  // confirm
  printf(
      "You entered:\n\t-plate: %s\n\t-street: %s\n\t-%s zone\n\t-time: %dh\n",
      plate, street, zones[zone].color, hours);

  // process
  float amount = zones[zone].tax * hours;
  printf("You have to pay: %0.1f RON", amount);

  // save to history
  history[nrParkings].licensePlate = plate;
  history[nrParkings].street = street;
  history[nrParkings].time = hours;
  history[nrParkings].zone = zones[zone];
  history[nrParkings].tax = amount;

  nrParkings++;
}

void printHistory() {
  clearScreen();
  printf("You have %d parkings in history.\n", nrParkings);

  for (int i = 0; i < nrParkings; i++) {
    printf("%d) %s - %s - %s zone - %d h - %0.1f RON\n", i + 1,
           history[i].licensePlate, history[i].street, history[i].zone.color,
           history[i].time, history[i].tax);
  }
}

void displayAbout() {
  clearScreen();
  printf("Online parking payment system\n");
  printf("-----------------------------\n");
  printf("\tMaria Maiorescu\n\tComputer Science 1\n\t2026\n");
}

void displayZoneTariffs() {
  clearScreen();
  printf("Tariffs for parking zones\n");
  printf("-------------------------\n");

  for (int i = 0; i < nrZones; i++) {
    printf("%s zone: %0.1f RON/h\n", zones[i].color, zones[i].tax);
  }
}

void displayMainMenu() {
  clearScreen();
  printf("----------------------\n");
  printf("Parking payment system\n");
  printf("----------------------\n");
  printf("1 - Parking zones & tariffs\n");
  printf("2 - Pay for parking\n");
  printf("3 - Parking history\n");
  printf("4 - About\n");

  printf("0 - Exit\n");
  printf("--------------\n");
}

void menu(int op) {
  switch (op) {
    case 0: // exit
      break;
    case 1: // display parking zones
      displayZoneTariffs();
      break;
    case 2: // pay for parking
      payment();
      break;
    case 3: // parking history
      printHistory();
      break;
    case 4: // about
      displayAbout();
      break;
    default: // invalid option
      printf("Invalid option!\n");
  }
  if (op) {
    waitForEnter();
  }
}

int main() {
  int option;

  initZones();

  do {
    displayMainMenu();
    printf("Enter option: ");
    if (scanf("%d", &option) != 1) { // if the user typed garbage
      option = 9999;                 // treat it as invalid
    }
    menu(option);
  } while (option > 0);

  return 0;
}
