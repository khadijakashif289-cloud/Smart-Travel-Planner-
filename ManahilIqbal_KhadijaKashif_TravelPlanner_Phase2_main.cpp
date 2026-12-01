#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Function Prototypes
int displayMenu();

void getTripDetails(int&, int&, int&, int&, int&,
    string&, int&, int&);

int selectDestination(string&, int&, int&, int);

int selectActivities(int);

int calculateTripCost(int, int, int, int, int, int,
    int&, int&);

void checkBudget(int, int);

void displayCostBreakdown(int, int, int, int, string, int);


// MENU DISPLAY FUNCTION
int displayMenu()
{
    int choice;

    cout << "\n TRIP PLANNER " << endl;
    cout << "1. Plan a New Trip" << endl;
    cout << "2. Exit" << endl;
    cout << "Enter your choice: ";
    cin >> choice;

    return choice;
}


// MAIN FUNCTION
int main()
{
    int choice;
    int travellers, days, budget;

    int transportCost, activityCost, totaltripCost;
    int foodRate, foodCost;

    int accommodationCost, accommodationRate;

    string destination;

    do
    {
        choice = displayMenu();

        if (choice == 1)
        {
            getTripDetails(travellers, days, budget,
                transportCost, activityCost,
                destination, foodRate, accommodationRate);

            totaltripCost = calculateTripCost(
                travellers, days,
                accommodationRate, foodRate,
                transportCost, activityCost,
                accommodationCost, foodCost);

            checkBudget(totaltripCost, budget);

            displayCostBreakdown(accommodationCost,
                transportCost, activityCost,
                totaltripCost, destination, foodCost);
        }
        else if (choice == 2)
        {
            cout << "Thank you for visiting!" << endl;
        }
        else
        {
            cout << "Invalid Choice!" << endl;
        }

    } while (choice != 2);

    return 0;
}


// FUNCTION TO GET TRIP DETAILS
void getTripDetails(int& travellers, int& days, int& budget,
    int& transportCost, int& activityCost,
    string& destination, int& foodRate,
    int& accommodationRate)
{
    do
    {
        cout << "\nEnter number of travellers (1-10): ";
        cin >> travellers;

        if (travellers < 1 || travellers > 10)
            cout << "Invalid number of travellers!" << endl;

    } while (travellers < 1 || travellers > 10);


    do
    {
        cout << "Enter number of days: ";
        cin >> days;

        if (days <= 0)
            cout << "Invalid days!" << endl;

    } while (days <= 0);


    do
    {
        cout << "Enter budget (PKR): ";
        cin >> budget;

        if (budget < 0)
            cout << "Invalid budget!" << endl;

    } while (budget < 0);


    transportCost = selectDestination(
        destination, foodRate, accommodationRate, travellers);

    activityCost = selectActivities(travellers);
}


// FUNCTION TO SELECT DESTINATION
int selectDestination(string& destination,
    int& foodRate, int& accommodationRate, int travellers)
{
    int choice;
    int transportRate = 0;

    cout << "\n DESTINATIONS " << endl;
    cout << "1. Murree" << endl;
    cout << "2. Hunza" << endl;
    cout << "3. Swat" << endl;
    cout << "4. Naran" << endl;

    do
    {
        cout << "Enter destination choice: ";
        cin >> choice;

        if (choice == 1)
        {
            destination = "Murree";
            transportRate = 4000;
            foodRate = 3000;
            accommodationRate = 9000;
        }
        else if (choice == 2)
        {
            destination = "Hunza";
            transportRate = 15000;
            foodRate = 3000;
            accommodationRate = 12000;
        }
        else if (choice == 3)
        {
            destination = "Swat";
            transportRate = 6000;
            foodRate = 2000;
            accommodationRate = 8000;
        }
        else if (choice == 4)
        {
            destination = "Naran";
            transportRate = 8000;
            foodRate = 2500;
            accommodationRate = 10000;
        }
        else
        {
            cout << "Invalid choice!" << endl;
        }

    } while (choice < 1 || choice > 4);

    return transportRate * travellers;
}


// FUNCTION TO SELECT ACTIVITIES
int selectActivities(int travellers)
{
    int choice;
    int activityCost = 0;

    bool sightseeing = false;
    bool hiking = false;
    bool boating = false;
    bool museum = false;
    bool adventure = false;

    cout << "\n ACTIVITIES " << endl;
    cout << "1. Sightseeing - Rs. 600" << endl;
    cout << "2. Hiking - Rs. 1200" << endl;
    cout << "3. Boating - Rs. 1100" << endl;
    cout << "4. Museum - Rs. 350" << endl;
    cout << "5. Adventure - Rs. 1800" << endl;
    cout << "0. Finish" << endl;

    do
    {
        cout << "Enter activity choice: ";
        cin >> choice;

        if (choice == 1)
        {
            if (!sightseeing)
            {
                activityCost += 600 * travellers;
                sightseeing = true;
                cout << "Sightseeing selected successfully!" << endl;
            }
            else
                cout << "Sightseeing is already selected!" << endl;
        }

        else if (choice == 2)
        {
            if (!hiking)
            {
                activityCost += 1200 * travellers;
                hiking = true;
                cout << "Hiking selected successfully!" << endl;
            }
            else
                cout << "Hiking is already selected!" << endl;
        }

        else if (choice == 3)
        {
            if (!boating)
            {
                activityCost += 1100 * travellers;
                boating = true;
                cout << "Boating selected successfully!" << endl;
            }
            else
                cout << "Boating is already selected!" << endl;
        }

        else if (choice == 4)
        {
            if (!museum)
            {
                activityCost += 350 * travellers;
                museum = true;
                cout << "Museum selected successfully!" << endl;
            }
            else
                cout << "Museum is already selected!" << endl;
        }

        else if (choice == 5)
        {
            if (!adventure)
            {
                activityCost += 1800 * travellers;
                adventure = true;
                cout << "Adventure selected successfully!" << endl;
            }
            else
                cout << "Adventure is already selected!" << endl;
        }

        else if (choice == 0)
        {
            cout << "Activities selection completed!" << endl;
        }

        else
        {
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return activityCost;
}


// FUNCTION TO CALCULATE TOTAL TRIP COST
int calculateTripCost(int travellers, int days,
    int accommodationRate, int foodRate,
    int transportCost, int activityCost,
    int& accommodationCost, int& foodCost)
{
    int nights = days - 1;

    int rooms = (travellers + 1) / 2;

    accommodationCost = rooms * nights * accommodationRate;

    foodCost = travellers * days * foodRate;

    return accommodationCost + foodCost +
        transportCost + activityCost;
}


// FUNCTION TO CHECK BUDGET
void checkBudget(int totaltripCost, int budget)
{
    int remaining, exceeding;

    if (totaltripCost <= budget)
    {
        remaining = budget - totaltripCost;

        cout << "\nBudget Status: WITHIN BUDGET" << endl;
        cout << "Remaining amount: Rs. " << remaining << endl;
    }
    else
    {
        exceeding = totaltripCost - budget;

        cout << "\nBudget Status: OVER BUDGET" << endl;
        cout << "Exceeding amount: Rs. " << exceeding << endl;
    }
}


// FUNCTION TO DISPLAY COST BREAKDOWN
void displayCostBreakdown(int accommodationCost,
    int transportCost, int activityCost,
    int totaltripCost, string destination, int foodCost)
{
    cout << "\n===== COST BREAKDOWN =====" << endl;

    cout << "Selected Destination: " << destination << endl;
    cout << "Accommodation Cost: Rs. " << accommodationCost << endl;
    cout << "Transport Cost: Rs. " << transportCost << endl;
    cout << "Activity Cost: Rs. " << activityCost << endl;
    cout << "Food Cost: Rs. " << foodCost << endl;
    cout << "Total Trip Cost: Rs. " << totaltripCost << endl;
}
