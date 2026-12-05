/*
   PROJECT: Automatic Home Simulator
 t7  COURSE : Programming Fundamentals Lab (CS111L)

   NOTE: This version does NOT use <limits> or <sstream>.
*/

// ===================== HEADER FILES =====================
#include <iostream>      // cin and cout
#include <fstream>       // ifstream and ofstream (file reading/writing)
#include <string>        // string type, stoi()
using namespace std;

// ===================== CONSTANT =====================
const int MAX = 100;     // the most appliances we can store

// ===================== STRUCTURE =====================
struct Appliance
{
    int id;              // unique number, e.g. 101
    string name;         // AC, Light, Fan ...
    string room;         // Bedroom, Kitchen ...
    string status;       // "ON" or "OFF"
    int powerRating;     // in Watts
    int hoursUsed;       // hours used per day (0 to 24)
};

// ===================== GLOBAL VARIABLES =====================
Appliance appliances[MAX];
int totalAppliances = 0;

// ===================== FUNCTION DECLARATIONS =====================
int getInteger(string message);
void getText(string message, string &text);
int findAppliance(int searchID);
void addAppliance();
void searchAppliance();
void updateAppliance();
void deleteAppliance();
void controlAppliance();
void automaticMode();
void displayAll();
void electricityReport();
void sortAppliances();
void saveToFile();
void loadFromFile();

// ============================================================
// getInteger: keeps asking until the user types a valid number.
// (uses cin.ignore(1000, '\n') instead of numeric_limits)
// ============================================================
int getInteger(string message)
{
    int value;

    while (true)
    {
        cout << message;

        if (cin >> value)
        {
            cin.ignore(1000, '\n');      // remove leftover Enter
            return value;
        }
        else
        {
            cout << "Invalid input! Enter a number.\n";

            cin.clear();                 // repair cin
            cin.ignore(1000, '\n');      // throw away wrong text
        }
    }
}

// ============================================================
// getText: asks for text, does not accept an empty answer.
// ============================================================
void getText(string message, string &text)
{
    while (true)
    {
        cout << message;
        getline(cin, text);

        if (text.empty())
        {
            cout << "Input cannot be empty!\n";
        }
        else
        {
            return;
        }
    }
}

// ============================================================
// findAppliance: linear search. Returns position or -1.
// ============================================================
int findAppliance(int searchID)
{
    for (int i = 0; i < totalAppliances; i++)
    {
        if (appliances[i].id == searchID)
        {
            return i;
        }
    }

    return -1;
}

// ============================================================
// addAppliance
// ============================================================
void addAppliance()
{
    if (totalAppliances >= MAX)
    {
        cout << "Appliance storage is full!\n";
        return;
    }

    Appliance newAppliance;

    // ---- ID ----
    newAppliance.id = getInteger("Enter Appliance ID: ");

    while (newAppliance.id <= 0)
    {
        cout << "ID must be greater than zero.\n";
        newAppliance.id = getInteger("Enter Appliance ID: ");
    }

    if (findAppliance(newAppliance.id) != -1)
    {
        cout << "This ID already exists!\n";
        return;
    }

    // ---- Name and room ----
    getText("Enter Appliance Name (e.g. AC, Light, Fan): ", newAppliance.name);
    getText("Enter Room Name: ", newAppliance.room);

    // ---- Power rating ----
    newAppliance.powerRating = getInteger("Enter Power Rating (Watts): ");

    while (newAppliance.powerRating <= 0)
    {
        cout << "Power must be greater than zero.\n";
        newAppliance.powerRating = getInteger("Enter Power Rating (Watts): ");
    }

    // ---- Daily usage hours ----
    newAppliance.hoursUsed = getInteger("Enter Daily Usage Hours: ");

    while (newAppliance.hoursUsed < 0 || newAppliance.hoursUsed > 24)
    {
        cout << "Hours must be between 0 and 24.\n";
        newAppliance.hoursUsed = getInteger("Enter Daily Usage Hours: ");
    }

    newAppliance.status = "OFF";

    appliances[totalAppliances] = newAppliance;
    totalAppliances++;

    saveToFile();

    cout << "Appliance added successfully!\n";
}

// ============================================================
// searchAppliance
// ============================================================
void searchAppliance()
{
    int searchID = getInteger("Enter Appliance ID to search: ");

    int index = findAppliance(searchID);

    if (index != -1)
    {
        cout << "\nAppliance Found!\n";
        cout << "ID: " << appliances[index].id << endl;
        cout << "Name: " << appliances[index].name << endl;
        cout << "Room: " << appliances[index].room << endl;
        cout << "Status: " << appliances[index].status << endl;
        cout << "Power: " << appliances[index].powerRating << " W\n";
        cout << "Daily Hours: " << appliances[index].hoursUsed << endl;
    }
    else
    {
        cout << "Appliance not found!\n";
    }
}

// ============================================================
// updateAppliance
// ============================================================
void updateAppliance()
{
    int searchID = getInteger("Enter Appliance ID to update: ");

    int index = findAppliance(searchID);

    if (index == -1)
    {
        cout << "Appliance not found!\n";
        return;
    }

    int choice; 

    do
    {
        cout << "\n1. Update Name\n";
        cout << "2. Update Room\n";
        cout << "3. Update Power Rating\n";
        cout << "4. Update Daily Usage Hours\n";
        cout << "5. Back to Main Menu\n";

        choice = getInteger("Enter choice: ");

        switch (choice)
        {
            case 1:
                getText("Enter New Name: ", appliances[index].name);
                break;

            case 2:
                getText("Enter New Room: ", appliances[index].room);
                break;

            case 3:
            {
                int newPower = getInteger("Enter New Power Rating (Watts): ");

                if (newPower <= 0)
                {
                    cout << "Invalid power rating. Update cancelled.\n";
                }
                else
                {
                    appliances[index].powerRating = newPower;
                }
                break;
            }

            case 4:
            {
                int newHours = getInteger("Enter New Daily Usage Hours: ");

                if (newHours < 0 || newHours > 24)
                {
                    cout << "Invalid hours. Update cancelled.\n";
                }
                else
                {
                    appliances[index].hoursUsed = newHours;
                }
                break;
            }

            case 5:
                cout << "Returning to main menu.\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

        saveToFile();

    } while (choice != 5);
}

// ============================================================
// deleteAppliance
// ============================================================
void deleteAppliance()
{
    int deleteID = getInteger("Enter Appliance ID to delete: ");

    int index = findAppliance(deleteID);

    if (index == -1)
    {
        cout << "Appliance not found!\n";
        return;
    }

    // Shift later appliances one place to the left
    for (int i = index; i < totalAppliances - 1; i++)
    {
        appliances[i] = appliances[i + 1];
    }

    totalAppliances--;

    saveToFile();

    cout << "Appliance deleted successfully!\n";
}

// ============================================================
// controlAppliance: manual ON/OFF
// ============================================================
void controlAppliance()
{
    int searchID = getInteger("Enter Appliance ID: ");

    int index = findAppliance(searchID);

    if (index == -1)
    {
        cout << "Appliance not found!\n";
        return;
    }

    cout << "1. Turn ON\n";
    cout << "2. Turn OFF\n";

    int choice = getInteger("Enter choice: ");

    if (choice == 1)
    {
        appliances[index].status = "ON";
        cout << "Appliance turned ON!\n";
    }
    else if (choice == 2)
    {
        appliances[index].status = "OFF";
        cout << "Appliance turned OFF!\n";
    }
    else
    {
        cout << "Invalid choice!\n";
        return;
    }

    saveToFile();
}

// ============================================================
// automaticMode
// Rules:  AC    -> ON above 30, OFF below 20, else unchanged
//         Light -> ON if motion, OFF if no motion
// ============================================================
void automaticMode()
{
    string roomName;

    getText("Enter Room Name: ", roomName);

    int temperature = getInteger("Enter Room Temperature (C): ");
    int motion = getInteger("Motion detected? (1 = Yes, 0 = No): ");

    if (motion != 0 && motion != 1)
    {
        cout << "Invalid motion input!\n";
        return;
    }

    bool roomFound = false;

    for (int i = 0; i < totalAppliances; i++)
    {
        if (appliances[i].room == roomName)
        {
            roomFound = true;

            if (appliances[i].name == "AC")
            {
                if (temperature > 30)
                {
                    appliances[i].status = "ON";
                    cout << "AC turned ON automatically.\n";
                }
                else if (temperature < 20)
                {
                    appliances[i].status = "OFF";
                    cout << "AC turned OFF automatically.\n";
                }
                else
                {
                    cout << "AC unchanged (temperature is comfortable).\n";
                }
            }

            if (appliances[i].name == "Light")
            {
                if (motion == 1)
                {
                    appliances[i].status = "ON";
                    cout << "Light turned ON automatically.\n";
                }
                else
                {
                    appliances[i].status = "OFF";
                    cout << "Light turned OFF automatically.\n";
                }
            }
        }
    }

    if (!roomFound)
    {
        cout << "No appliances found in this room!\n";
    }

    saveToFile();
}

// ============================================================
// displayAll
// ============================================================
void displayAll()
{
    if (totalAppliances == 0)
    {
        cout << "No appliances registered!\n";
        return;
    }

    cout << "\n========== HOME APPLIANCES ==========\n";

    for (int i = 0; i < totalAppliances; i++)
    {
        cout << "\nID: " << appliances[i].id;
        cout << "\nName: " << appliances[i].name;
        cout << "\nRoom: " << appliances[i].room;
        cout << "\nStatus: " << appliances[i].status;
        cout << "\nPower: " << appliances[i].powerRating << " W";
        cout << "\nDaily Hours: " << appliances[i].hoursUsed;
        cout << "\n------------------------------------\n";
    }
}

// ============================================================
// electricityReport: kWh = Watts x Hours / 1000
// ============================================================
void electricityReport()
{
    double totalUnits = 0;

    for (int i = 0; i < totalAppliances; i++)
    {
        if (appliances[i].status == "ON")
        {
            double units = (appliances[i].powerRating * appliances[i].hoursUsed) / 1000.0;
            totalUnits += units;
        }
    }

    cout << "\nDaily Electricity Consumption: " << totalUnits << " kWh\n";
}

// ============================================================
// sortAppliances: bubble sort by ID
// ============================================================
void sortAppliances()
{
    for (int i = 0; i < totalAppliances - 1; i++)
    {
        for (int j = 0; j < totalAppliances - i - 1; j++)
        {
            if (appliances[j].id > appliances[j + 1].id)
            {
                Appliance temp = appliances[j];
                appliances[j] = appliances[j + 1];
                appliances[j + 1] = temp;
            }
        }
    }

    saveToFile();

    cout << "Appliances sorted by ID!\n";
}

// ============================================================
// saveToFile: one appliance per line, fields separated by |
// Example:  101|AC|Bedroom|ON|1500|8
// ============================================================
void saveToFile()
{
    ofstream file("home_data.txt");

    if (!file)
    {
        cout << "Unable to open file for saving!\n";
        return;
    }

    for (int i = 0; i < totalAppliances; i++)
    {
        file << appliances[i].id << "|"
             << appliances[i].name << "|"
             << appliances[i].room << "|"
             << appliances[i].status << "|"
             << appliances[i].powerRating << "|"
             << appliances[i].hoursUsed << endl;
    }

    file.close();
}

// ============================================================
// loadFromFile: reads fields directly from the file with
// getline(file, x, '|')  (no <sstream> needed)
// ============================================================
void loadFromFile()
{
    ifstream file("home_data.txt");

    if (!file)
    {
        cout << "No previous data found. Starting fresh.\n";
        return;
    }

    string id, name, room, status, power, hours;

    // Read the first field up to '|' (stops when file ends or array is full)
    while (totalAppliances < MAX && getline(file, id, '|'))
    {
        getline(file, name, '|');
        getline(file, room, '|');
        getline(file, status, '|');
        getline(file, power, '|');
        getline(file, hours);          // last field ends with Enter, not '|'

        try
        {
            Appliance a;

            a.id = stoi(id);
            a.name = name;
            a.room = room;
            a.status = status;
            a.powerRating = stoi(power);
            a.hoursUsed = stoi(hours);

            if (findAppliance(a.id) == -1 &&
                a.id > 0 &&
                a.powerRating > 0 &&
                a.hoursUsed >= 0 &&
                a.hoursUsed <= 24 &&
                (a.status == "ON" || a.status == "OFF"))
            {
                appliances[totalAppliances] = a;
                totalAppliances++;
            }
        }
        catch (...)
        {
            cout << "Skipping an invalid file record.\n";
        }
    }

    file.close();

    cout << totalAppliances << " appliance records loaded.\n";
}

// ============================================================
// main
// ============================================================
int main()
{
    loadFromFile();

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       AUTOMATIC HOME SIMULATOR\n";
        cout << "====================================\n";

        cout << "1. Add Appliance\n";
        cout << "2. Search Appliance\n";
        cout << "3. Update Appliance\n";
        cout << "4. Delete Appliance\n";
        cout << "5. Control Appliance\n";
        cout << "6. Automatic Mode\n";
        cout << "7. Display All Appliances\n";
        cout << "8. Electricity Report\n";
        cout << "9. Sort Appliances\n";
        cout << "10. Exit\n";

        choice = getInteger("Enter Your Choice: ");

        switch (choice)
        {
            case 1:  addAppliance();      break;
            case 2:  searchAppliance();   break;
            case 3:  updateAppliance();   break;
            case 4:  deleteAppliance();   break;
            case 5:  controlAppliance();  break;
            case 6:  automaticMode();     break;
            case 7:  displayAll();        break;
            case 8:  electricityReport(); break;
            case 9:  sortAppliances();    break;

            case 10:
                saveToFile();
                cout << "Thank you for using Home Simulator!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 10);

    return 0;
}
