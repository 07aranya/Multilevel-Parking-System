#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>   // For Time tracking
#include <math.h>   // For Rounding billing
#include <conio.h>  // For keyboard input (Simulation)
#include <windows.h>// For cursor control & colors

// --- Configuration ---
#define FLOORS 3
#define SPOTS_PER_FLOOR 10
#define BIKE_RATE 20.0
#define CAR_RATE 50.0
#define VIP_DISCOUNT 0.20 // 20% off for VIPs
#define VIP_PASSCODE 1234 // Simple pincode
#define DB_FILE "parking_db.dat"
#define LOG_FILE "revenue_log.txt"

// --- Colors ---
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define CYAN    "\x1b[36m"
#define MAGENTA "\x1b[35m"
#define RESET   "\x1b[0m"

// --- Data Structure ---
typedef struct {
    int occupied;        // 0 or 1
    char vehicleNo[20];
    int type;            // 1=Bike, 2=Car
    int isVIP;           // 0=Regular, 1=VIP
    time_t entryTime;
} Spot;

Spot building[FLOORS][SPOTS_PER_FLOOR];

// --- Prototypes ---
void loadData();
void saveData();
void logTransaction(char* vNum, float amount, double duration, int isVIP);
void displayVisuals();
void parkVehicle();
void removeVehicle();
void searchVehicle();
void printTicket(int floor, int spot, char* vNum, int type, int isVIP);
void startBigDrivingSimulation(int targetSpotIndex, int floorIndex); // UPDATED
void gotoxy(int x, int y);
void clearScreen();

// --- Main ---
int main() {
    loadData();

    int choice;
    while(1) {
        displayVisuals();

        printf("\n    %s=== MASTER PARKING SYSTEM (v3.0) ===%s\n", MAGENTA, RESET);
        printf("    1. Park Vehicle (Entry)\n");
        printf("    2. Remove Vehicle (Exit/Bill)\n");
        printf("    3. Find My Vehicle\n");
        printf("    4. Save & Exit\n");
        printf("    Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: parkVehicle(); break;
            case 2: removeVehicle(); break;
            case 3: searchVehicle(); break;
            case 4:
                saveData();
                printf("System Saved. Goodbye!\n");
                return 0;
            default: printf("Invalid choice!\n");
        }
        printf("\nPress Enter to continue...");
        getch();
    }
    return 0;
}

// --- VISUALIZATION ---
void clearScreen() { system("cls"); }

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void displayVisuals() {
    clearScreen();
    // Dashboard Stats
    int freeL1 = 0, freeL2 = 0, freeL3 = 0;
    for(int j=0; j<SPOTS_PER_FLOOR; j++) {
        if(!building[0][j].occupied) freeL1++;
        if(!building[1][j].occupied) freeL2++;
        if(!building[2][j].occupied) freeL3++;
    }

    printf("\n");
    printf("        %sPARKING TOWER STATUS%s\n", CYAN, RESET);
    printf("   Rates: Bike $%.0f | Car $%.0f | VIP: -20%%\n", BIKE_RATE, CAR_RATE);
    printf("   Free:  L1:%d | L2:%d | L3:%d\n\n", freeL1, freeL2, freeL3);

    printf("       _________________________________________________________________\n");
    for (int i = FLOORS - 1; i >= 0; i--) {
        printf("      |                                                                 |\n");
        if (i == 0)      printf("      | LEVEL 1 (BIKES)                                                 |\n");
        else             printf("      | LEVEL %d (CARS)                                                  |\n", i + 1);

        printf("      | ");
        for (int j = 0; j < SPOTS_PER_FLOOR; j++) printf("  %02d  ", j + 1);
        printf(" |\n");

        printf("      | ");
        for (int j = 0; j < SPOTS_PER_FLOOR; j++) {
            if (building[i][j].occupied) {
                // Color Code: VIPs get Magenta, Regular get Red
                char* color = building[i][j].isVIP ? MAGENTA : RED;
                char* icon  = (building[i][j].type == 1) ? "(oo)" : "/__\\";
                printf(" %s%s%s ", color, icon, RESET);
            } else {
                printf(" %s....%s ", GREEN, RESET);
            }
        }
        printf(" |\n");
        printf("      |_________________________________________________________________|\n");
    }
    printf("\n");
}

// --- NEW BIGGER SIMULATION ---
void startBigDrivingSimulation(int targetSpotIndex, int floorIndex) {
    // 15 Rows x 60 Columns Map (WIDESCREEN)
    char map[15][61] = {
        "############################################################",
        "#  |01| |02| |03| |04| |05| |06| |07| |08| |09| |10|       #",
        "#  |  | |  | |  | |  | |  | |  | |  | |  | |  | |  |       #", // Parking Slots Top
        "#                                                          #",
        "#      ----------------------------------------------      #", // Lane Divider
        "#                                                          #",
        "#                                                          #", // Driving Lane
        "#      --->   DRIVE TO THE GREEN 'P' MARKER   <---         #",
        "#                                                          #",
        "#      ----------------------------------------------      #", // Lane Divider
        "#                                                          #",
        "#  |  | |  | |  | |  | |  | |  | |  | |  | |  | |  |       #", // Parking Slots Bottom (Optional visual)
        "#  |__| |__| |__| |__| |__| |__| |__| |__| |__| |__|       #",
        "#                     ENTRY GATE                           #",
        "############################################################"
    };

    int carX = 25, carY = 12; // Start near Entry Gate
    int targetX, targetY;

    // Calculate Target Position based on Index (0-9)
    // Only mapping to Top Row for simplicity in this visual style
    targetX = 4 + (targetSpotIndex * 5);
    targetY = 2;

    // Place Target
    map[targetY][targetX] = 'P';

    system("cls");
    printf("\n%s=== MANUAL DRIVE MODE (WIDESCREEN) ===%s\n", CYAN, RESET);
    printf("Controls: W/A/S/D. Park on the 'P'.\n");
    printf("Press any key to start...");
    getch();

    while (1) {
        // Draw Map
        gotoxy(0, 4);
        for (int i = 0; i < 15; i++) {
            for (int j = 0; j < 60; j++) {
                if (i == carY && j == carX) {
                    printf("%sA%s", YELLOW, RESET); // User Car
                } else if (i == targetY && j == targetX) {
                    printf("%sP%s", GREEN, RESET); // Parking Spot
                } else {
                    printf("%c", map[i][j]);
                }
            }
            printf("\n");
        }

        if (carX == targetX && carY == targetY) {
            printf("\n%s    PERFECT PARKING!    %s\n", GREEN, RESET);
            Sleep(1000);
            break;
        }

        if (_kbhit()) {
            char key = _getch();
            int nextX = carX;
            int nextY = carY;

            if (key == 'w' || key == 'W') nextY--;
            if (key == 's' || key == 'S') nextY++;
            if (key == 'a' || key == 'A') nextX--;
            if (key == 'd' || key == 'D') nextX++;

            // Collision Detection
            if (map[nextY][nextX] != '#' && map[nextY][nextX] != '|' && map[nextY][nextX] != '-') {
                carX = nextX;
                carY = nextY;
            }
        }
        Sleep(30); // Faster update for smooth feel
    }
}

// --- LOGIC ---
void parkVehicle() {
    int type, isVIP = 0, passInput;
    char vNum[20];
    char valetChoice;
    int parked = 0;

    printf("\n--- CHECK-IN ---\n");
    printf("1. Regular Entry\n");
    printf("2. VIP Entry (Gold Card)\n");
    printf("Select Option: ");
    int entryOpt;
    scanf("%d", &entryOpt);

    if (entryOpt == 2) {
        printf("Enter VIP Passcode: ");
        scanf("%d", &passInput);
        if (passInput == VIP_PASSCODE) {
            printf("%sVIP Access Granted! (20%% Discount Applied)%s\n", MAGENTA, RESET);
            isVIP = 1;
        } else {
            printf("%sInvalid Passcode. Proceeding as Regular.%s\n", RED, RESET);
        }
    }

    printf("Vehicle Type (1=Bike, 2=Car): ");
    scanf("%d", &type);
    printf("License Plate: ");
    scanf("%s", vNum);

    // Ask for Valet
    printf("Do you want Valet Service? (Skip Driving) (y/n): ");
    while ((getchar()) != '\n'); // clear buffer
    scanf("%c", &valetChoice);

    // Logic: VIPs/Cars prefer L1/L2
    int startFloor = 0, endFloor = 2;
    if(type == 2) startFloor = 1; // Cars start at L2
    if(isVIP) startFloor = 0;     // VIPs can park anywhere (even L1 if space permits)

    for (int i = startFloor; i <= endFloor; i++) {
        for (int j = 0; j < SPOTS_PER_FLOOR; j++) {
            if (building[i][j].occupied == 0) {

                // --- VALET DECISION ---
                if (valetChoice == 'n' || valetChoice == 'N') {
                    // Manual Drive
                    startBigDrivingSimulation(j, i);
                } else {
                    // Valet
                    printf("\n%s[VALET] Driver is parking your vehicle...%s", CYAN, RESET);
                    Sleep(1500); // Fake delay
                    printf("\n%s[VALET] Parked successfully!%s\n", GREEN, RESET);
                    Sleep(500);
                }

                // Save Data
                building[i][j].occupied = 1;
                building[i][j].type = type;
                building[i][j].isVIP = isVIP;
                strcpy(building[i][j].vehicleNo, vNum);
                building[i][j].entryTime = time(NULL);

                printTicket(i, j, vNum, type, isVIP);
                saveData();
                parked = 1;
                goto finish_park;
            }
        }
    }

    finish_park:
    if (!parked) printf("%sParking Full!%s\n", RED, RESET);
}

void removeVehicle() {
    char vNum[20];
    int found = 0;

    printf("\n--- CHECK-OUT ---\n");
    printf("Enter Vehicle Number: ");
    scanf("%s", vNum);

    for (int i = 0; i < FLOORS; i++) {
        for (int j = 0; j < SPOTS_PER_FLOOR; j++) {
            if (building[i][j].occupied && strcmp(building[i][j].vehicleNo, vNum) == 0) {

                time_t now = time(NULL);
                double hours = difftime(now, building[i][j].entryTime) / 3600.0;
                if(hours < 0.01) hours = 1.0;
                else hours = ceil(hours);

                float rate = (building[i][j].type == 1) ? BIKE_RATE : CAR_RATE;
                float total = hours * rate;

                // --- VIP CALCULATION ---
                if (building[i][j].isVIP) {
                    float discount = total * VIP_DISCOUNT;
                    printf("\n%s*** VIP MEMBER DETECTED ***%s\n", MAGENTA, RESET);
                    printf("Standard Total: $%.2f\n", total);
                    printf("VIP Discount  : -$%.2f\n", discount);
                    total -= discount; // Apply Discount
                }

                printf("\n%s$$$ FINAL INVOICE $$$%s\n", YELLOW, RESET);
                printf("Vehicle: %s\n", vNum);
                printf("Hours  : %.2f\n", hours);
                printf("AMOUNT : $%s%.2f%s\n", GREEN, total, RESET);

                logTransaction(vNum, total, hours, building[i][j].isVIP);

                building[i][j].occupied = 0;
                saveData();
                found = 1;
                break;
            }
        }
        if(found) break;
    }
    if(!found) printf("Vehicle not found.\n");
}

void searchVehicle() {
    char vNum[20];
    int found = 0;
    printf("\n--- SEARCH ---\n");
    printf("Vehicle Number: ");
    scanf("%s", vNum);
    for (int i=0; i<FLOORS; i++) {
        for (int j=0; j<SPOTS_PER_FLOOR; j++) {
            if (building[i][j].occupied && strcmp(building[i][j].vehicleNo, vNum) == 0) {
                printf("\n%sFOUND!%s Lvl %d, Spot %d\n", GREEN, RESET, i+1, j+1);
                if(building[i][j].isVIP) printf("%s(VIP Vehicle)%s\n", MAGENTA, RESET);
                found=1;
            }
        }
    }
    if(!found) printf("Not found.\n");
}

// --- FILES & UTILS ---
void saveData() {
    FILE *f = fopen(DB_FILE, "wb");
    if(f) { fwrite(building, sizeof(Spot), FLOORS*SPOTS_PER_FLOOR, f); fclose(f); }
}

void loadData() {
    FILE *f = fopen(DB_FILE, "rb");
    if(f) { fread(building, sizeof(Spot), FLOORS*SPOTS_PER_FLOOR, f); fclose(f); }
    else memset(building, 0, sizeof(building));
}

void logTransaction(char* vNum, float amount, double duration, int isVIP) {
    FILE *fp = fopen(LOG_FILE, "a");
    if(!fp) return;
    time_t t = time(NULL);
    char *tm = ctime(&t);
    tm[strlen(tm)-1] = 0;
    fprintf(fp, "[%s] %s | $%.2f | %s\n", tm, vNum, amount, isVIP ? "VIP" : "REG");
    fclose(fp);
}

void printTicket(int floor, int spot, char* vNum, int type, int isVIP) {
    clearScreen();
    printf("\n%s--------------------------------%s\n", isVIP ? MAGENTA : CYAN, RESET);
    printf("      PARKING TICKET %s\n", isVIP ? "(VIP)" : "");
    printf("%s--------------------------------%s\n", isVIP ? MAGENTA : CYAN, RESET);
    printf(" Plate : %s\n", vNum);
    printf(" Slot  : Level %d - %02d\n", floor+1, spot+1);
    printf(" Time  : %s", ctime(&building[floor][spot].entryTime));
    printf("--------------------------------\n");
}



