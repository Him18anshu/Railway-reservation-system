#include <iostream>
#include <string.h>

using namespace std;

class Train {
private:
    int trainNumber;
    char trainName[50];
    char source[50];
    char destination[50];
    char trainTime[10];

    static int trainCount; 

public:
    
    Train() {
        trainNumber = 0;
        strcpy(trainName, "");
        strcpy(source, "");
        strcpy(destination, "");
        strcpy(trainTime, "");
        trainCount++;
    }

    
    Train(int num, const char* name, const char* src, const char* dest, const char* time) {
        trainNumber = num;
        strcpy(trainName, name);
        strcpy(source, src);
        strcpy(destination, dest);
        strcpy(trainTime, time);
        trainCount++;
    }

    
    ~Train() {
        trainCount--;
    }

    
    static int getTrainCount() {
        return trainCount;
    }

   
    int getTrainNumber() { return trainNumber; }
    
   
    void setTrainNumber(int n) { trainNumber = n; }

    void inputTrainDetails() {
        cout << "Enter Train Number: ";
        cin >> trainNumber;
        cin.ignore(); 
        cout << "Enter Train Name: ";
        cin.getline(trainName, 50);
        cout << "Enter Source: ";
        cin.getline(source, 50);
        cout << "Enter Destination: ";
        cin.getline(destination, 50);
        cout << "Enter Time (e.g., 14:30): ";
        cin.getline(trainTime, 10);
    }

    void displayTrainDetails() {
        cout << "------------------------------------" << endl;
        cout << "Train No   : " << trainNumber << endl;
        cout << "Name       : " << trainName << endl;
        cout << "Route      : " << source << " to " << destination << endl;
        cout << "Time       : " << trainTime << endl;
    }
};


int Train::trainCount = 0;


class RailwaySystem {
private:
    Train trains[100]; 
    int totalTrains;   

public:
    RailwaySystem() {
        totalTrains = 0;
    }

    void addTrain() {
        if (totalTrains < 100) {
            trains[totalTrains].inputTrainDetails();
            totalTrains++;
            cout << "\nTrain record added successfully!" << endl;
        } else {
            cout << "System full! Cannot add more trains." << endl;
        }
    }

    void displayAllTrains() {
        if (totalTrains == 0) {
            cout << "No records found." << endl;
            return;
        }
        cout << "\n--- All Train Records ---" << endl;
        for (int i = 0; i < totalTrains; i++) {
            trains[i].displayTrainDetails();
        }
    }

    void searchTrainByNumber(int number) {
        bool found = false;
        for (int i = 0; i < totalTrains; i++) {
            if (trains[i].getTrainNumber() == number) {
                cout << "\nTrain Found:" << endl;
                trains[i].displayTrainDetails();
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "No train found with Number: " << number << endl;
        }
    }
};


int main() {
    RailwaySystem system;
    int choice;

    cout << "--- Welcome to Railway Reservation System ---" << endl;
    
   
    cout << "Initial setup: Please enter 3 train records." << endl;
    for(int i = 0; i < 3; i++) {
        cout << "\nRecord #" << i+1 << ":" << endl;
        system.addTrain();
    }

    do {
        cout << "\n--- MENU ---" << endl;
        cout << "1. Add New Train" << endl;
        cout << "2. Display All Trains" << endl;
        cout << "3. Search Train by Number" << endl;
        cout << "4. Show Total Train Objects (Static)" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.addTrain();
                break;
            case 2:
                system.displayAllTrains();
                break;
            case 3:
                int searchNum;
                cout << "Enter Train Number to search: ";
                cin >> searchNum;
                system.searchTrainByNumber(searchNum);
                break;
            case 4:
                cout << "Total Train objects currently in memory: " << Train::getTrainCount() << endl;
                break;
            case 5:
                cout << "Exiting system. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}