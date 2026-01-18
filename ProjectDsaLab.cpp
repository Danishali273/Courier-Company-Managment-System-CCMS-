#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include<windows.h>
using namespace std;

struct Parcel {
    int trackingID;
    string receiverName, receiverCity, receiverAddress, senderName, senderCity, status;
    float weight;
    int deliveryCharges, cost, totalAmount;
    Parcel* next;

    Parcel() : trackingID(0), weight(0), deliveryCharges(0), cost(0), totalAmount(0), status("BOOKED"), next(nullptr) {}
};

Parcel* head = nullptr;
int trcID = 1000;

// Helper function to find a parcel by tracking ID
Parcel* findByID(Parcel* head, int id) {
    Parcel* current = head;
    while (current) {
        if (current->trackingID == id)
            return current;
        current = current->next;
    }
    return nullptr;
}

// Calculate delivery amount based on service type
void calculateAmount(Parcel* parcel) {
    int choice;
    do {
        cout << "Choose Service Type:\n1. Normal (300 Rs/kg)\n2. Fast (+200 Rs)\nChoice: ";
        cin >> choice;
        if (choice != 1 && choice != 2) cout << "Invalid choice. Try again.\n";
    } while (choice != 1 && choice != 2);

    parcel->deliveryCharges = 300 * parcel->weight + (choice == 2 ? 200 : 0);
    parcel->totalAmount = parcel->deliveryCharges + parcel->cost;
    cout << "Delivery Charges: " << parcel->deliveryCharges << " Rs\n";
    cout << "Total Amount: " << parcel->totalAmount << " Rs\n";
}

// Input parcel details
void getDetails(Parcel* parcel) {
    cin.ignore();
    cout << "Receiver's Name: "; getline(cin, parcel->receiverName);
    cout << "Receiver's City: "; getline(cin, parcel->receiverCity);
    cout << "Receiver's Address: "; getline(cin, parcel->receiverAddress);
    cout << "Sender's Name: "; getline(cin, parcel->senderName);
    cout << "Sender's City: "; getline(cin, parcel->senderCity);
    do {
        cout << "Weight (kg): "; cin >> parcel->weight;
        if (parcel->weight <= 0) cout << "Weight must be greater than 0.\n";
    } while (parcel->weight <= 0);
    do {
        cout << "Cost: "; cin >> parcel->cost;
        if (parcel->cost < 0) cout << "Cost cannot be negative.\n";
    } while (parcel->cost < 0);
}

// Book a new parcel
void bookParcel(Parcel*& head) {
    Parcel* newParcel = new Parcel;
    newParcel->trackingID = ++trcID;
    cout<<"\n------------------\n";
    cout<<"    BOOK PARCEL     \n";
    cout<<"-------------------\n";
    cout << "Tracking ID: " << newParcel->trackingID << "\n";
    getDetails(newParcel);
    system("CLS");
    calculateAmount(newParcel);

    if (!head) {
        head = newParcel;
    } else {
        Parcel* current = head;
        while (current->next)
            current = current->next;
        current->next = newParcel;
    }
    cout << "Parcel booked successfully.\n";
}

// Display parcel details
void display(Parcel* parcel) {
    cout << setw(5) << parcel->trackingID << setw(15) << parcel->senderName
         << setw(15) << parcel->senderCity << setw(15) << parcel->receiverName
         << setw(14) << parcel->receiverCity << setw(8) << parcel->weight
         << setw(12) << parcel->deliveryCharges << setw(15) << parcel->status << "\n";
}

// Display parcels with optional filters
void displayFiltered(Parcel* head, const string& filterField = "", const string& filterValue = "") {
    cout << setw(5) << "ID" << setw(15) << "Sender"<< setw(15) << "SenderCity" 
         << setw(15) << "Receiver" << setw(15) << "ReceiverCity"<< setw(10) << "Weight" 
         << setw(12) << "Charges" << setw(12) << "Status" << "\n";
    cout << string(110, '-') << "\n";

    Parcel* current = head;
    
    bool found = false;
    while (current) {
        if (filterField.empty() || 
            (filterField == "receiverCity" && current->receiverCity == filterValue) ||  //same destination
            (filterField == "senderName" && current->senderName == filterValue) ||      //same sender
            (filterField == "sameCity" && current->senderCity == current->receiverCity)) { //with in a same city
            display(current);
            found = true;
        }
        current = current->next;
    }
    if (!found) cout << "No parcels match the criteria.\n";
}

// Update status
void changeStatus(Parcel* head) {
    int id;
    cout << "Enter Tracking ID: ";
    cin >> id;
    Parcel* parcel = findByID(head, id);
    if (parcel) {
        cout << "New Status: ";
        cin.ignore();
        getline(cin, parcel->status);
        cout << "Status updated successfully.\n";
    } else {
        cout << "Parcel not found.\n";
    }
}

void changeStatusInBulk(Parcel* head) {
    int choice;
    string city, senderName, newStatus;

    cout << "Change Status by:\n";
    cout << "1. Receiver City\n";
    cout << "2. Sender Name\n";
    cout << "Enter your choice: ";
    cin >> choice;

    cout << "Update Status: ";
    cin.ignore();
    getline(cin,newStatus);

    Parcel* curr = head;
    bool statusChanged = false;

    if (choice == 1) {
        cout << "Enter Receiver City: ";
        cin >> city;

        while (curr != NULL) {
            if (curr->receiverCity == city) {
                curr->status = newStatus;
                statusChanged = true;
            }
            curr = curr->next;
        }
    } else if (choice == 2) {
        cout << "Enter Sender Name: ";
        cin >> senderName;

        while (curr != NULL) {
            if (curr->senderName == senderName) {
                curr->status = newStatus;
                statusChanged = true;
            }
            curr = curr->next;
        }
    } else {
        cout << "Invalid choice. Please select 1 or 2.\n";
        return;
    }

    if (statusChanged) {
        cout << "Status updated successfully.\n";
    } else {
        cout << "No parcels matched the given criteria.\n";
    }
}


// Cancel a booking
void cancelBooking(Parcel*& head) {
    int id;
    cout << "Enter Tracking ID: ";
    cin >> id;
    Parcel* current = head, *prev = nullptr;
    while (current && current->trackingID != id) {
        prev = current;
        current = current->next;
    }
    if (current) {
        if (!prev) {
            head = current->next;
        } else {
            prev->next = current->next;
        }
        delete current;
        cout << "Booking cancelled successfully.\n";
    } else {
        cout << "Parcel not found.\n";
    }
}

// Save parcel data to file
void saveToFile(Parcel* head) {
    ofstream outFile("parcel_data.txt");
    if (!outFile) {
        cout << "Error opening file for saving.\n";
        return;
    }
    Parcel* current = head;
    while (current) {
        outFile << current->trackingID << "," << current->receiverName << ","
                << current->receiverCity << "," << current->receiverAddress << ","
                << current->senderName << "," << current->senderCity << ","
                << current->status << "," << current->weight << ","
                << current->deliveryCharges << "," << current->cost << ","
                << current->totalAmount << "\n";
        current = current->next;
    }
    outFile.close();
    cout << "Parcel data saved successfully.\n";
}

// Function to load parcel data from file
void loadFromFile(Parcel*& head) {
    ifstream inFile("parcel_data.txt");
    if (!inFile) {
        cout << "No saved data found.\n";
        return;
    }

    Parcel* current = nullptr;
    string line;
    int maxTrackingID = 0; // To track the highest tracking ID

    while (getline(inFile, line)) {
        stringstream ss(line);
        Parcel* newParcel = new Parcel;
        string token;

        // Read trackingID
        getline(ss, token, ',');
        newParcel->trackingID = stoi(token);
        maxTrackingID = max(maxTrackingID, newParcel->trackingID); // Update max ID

        // Read receiverName
        getline(ss, newParcel->receiverName, ',');

        // Read receiverCity
        getline(ss, newParcel->receiverCity, ',');

        // Read receiverAddress
        getline(ss, newParcel->receiverAddress, ',');

        // Read senderName
        getline(ss, newParcel->senderName, ',');

        // Read senderCity
        getline(ss, newParcel->senderCity, ',');

        // Read status
        getline(ss, newParcel->status, ',');

        // Read weight
        getline(ss, token, ',');
        newParcel->weight = stof(token);

        // Read deliveryCharges
        getline(ss, token, ',');
        newParcel->deliveryCharges = stoi(token);

        // Read cost
        getline(ss, token, ',');
        newParcel->cost = stoi(token);

        // Read totalAmount
        getline(ss, token, ',');
        newParcel->totalAmount = stoi(token);

        newParcel->next = nullptr;

        if (head == nullptr) {
            head = newParcel;
        } else {
            current->next = newParcel;
        }
        current = newParcel;
    }

    // Update global tracking ID to be one greater than the maximum ID found
    trcID = maxTrackingID;

    inFile.close();
    cout << "Parcel data loaded from 'parcel_data.txt'.\n";
}

// Function to track a parcel by its tracking ID
void trackParcelByID(Parcel* head) {
    int id;
    cout << "Enter Tracking ID: ";
    cin >> id;

    Parcel* parcel = findByID(head, id);
    if (parcel) {
        system("CLS");
        cout << "\n-------------------------\n";
        cout << "     Consignee Details:\n";
        cout << "---------------------------\n";
        cout << "Tracking ID: " << parcel->trackingID << "\n";
        cout << "Consignee Name: " << parcel->receiverName << "\n";
        cout << "Consignee City: " << parcel->receiverCity << "\n";
        cout << "Address: " << parcel->receiverAddress << "\n";
        cout << "Amount: " << parcel->totalAmount << "\n";
        cout << "---------------------------\n";
        cout << "     Shipper Details:\n";
        cout << "---------------------------\n";
        cout << "Shipper Name: " << parcel->senderName << "\n";
        cout << "Shipper City: " << parcel->senderCity << "\n\n";

        if (parcel->status == "BOOKED") {
            cout << "Your parcel is " << parcel->status << ". You will receive it within 3-4 days.\n";
        } else if (parcel->status == "Out For Delivery") {
            cout << "Your parcel is " << parcel->status << ". You will receive it today.\n";
        } else if (parcel->status == "Delivered") {
            cout << "Your parcel has been " << parcel->status << ".\n";
        } else if (parcel->status == "In Transit") {
            cout << "Your parcel is currently " << parcel->status << ". Please check back for updates.\n";
        } else if (parcel->status == "Arrived at Warehouse") {
            cout << "Your parcel has " << parcel->status << " and is awaiting further processing.\n";
        } else {
            cout << "Status: " << parcel->status << "\n";
        }
    } else {
        cout << "Parcel with Tracking ID " << id << " not found.\n";
    }
}

void displayTotalRevenue(Parcel* head) {
    float revenue = 0;
    Parcel* current = head;
    while (current != nullptr) {
        revenue += current->deliveryCharges;
        current = current->next;
    }
    cout << "Total Revenue Generated: " << revenue << " Rs.\n";
}
// Function to display all parcels currently in transit
void displayInTransit(Parcel* head) {
    Parcel* current = head;
    cout << "Parcels in transit:\n";
    while (current != nullptr) {
        if (current->status == "In Transit" || current->status == "Out for Delivery") {
            display(current);
        }
        current = current->next;
    }
}

void displayOptionsMenu() {
    int choice;
    do{
    system("CLS");
    cout << "\n=== Display Options ===\n";
    cout << "1. Display All Parcels\n";
    cout << "2. Display by Receiver City\n";
    cout << "3. Display Same City Parcels\n";
    cout << "4. Display by Sender Name\n";
    cout << "5. Display Parcels in Transit\n";
    cout << "6. Back to Main Menu\n";
    cout << "Choice: ";
    cin >> choice;

    switch (choice) {
            case 1: displayFiltered(head);
            system("pause");
            system("CLS");
            break;
            
            case 2: {
                string city;
                cout << "Enter Receiver City: ";
                cin >> city;
                displayFiltered(head, "receiverCity", city);
                system("pause");
                system("CLS");
                break;
                }
            case 3: 
                displayFiltered(head, "sameCity");
                system("pause");
                system("CLS");
                break;
            case 4: {
                string sender;
                cout << "Enter Sender Name: ";
                cin.ignore();
                getline(cin, sender);
                displayFiltered(head, "senderName", sender);
                system("pause");
                system("CLS");
                break;
            }
            case 5: displayInTransit(head);
                system("pause");
                system("CLS");
                break;
            case 6: cout<< "Returning to Main Menu...\n";
                system("pause");
                system("CLS");
                break;
            default: 
                cout << "Invalid choice.\n";
                system("pause");
                system("CLS");
            
    }
    }while(choice!=6);
}

void updateStatusMenu() {
    int choice;
    do{
    system("CLS");
    cout << "\n=== Update Status ===\n";
    cout << "1. Update Status by Tracking ID\n";
    cout << "2. Update Status in Bulk\n";
    cout << "3. Back to Main Menu\n";
    cout << "Choice: ";
    cin >> choice;

    switch(choice){
        case 1: changeStatus(head);
        system("pause");
        system("CLS"); 
        break;
        case 2: changeStatusInBulk(head);
        system("pause");
        system("CLS");
        break;
        case 3: cout<< "Returning to Main Menu...\n";
        system("pause");
        system("CLS"); 
        break;
        default: cout << "Invalid choice.\n";
        system("pause");
        system("CLS");
    }
    }while(choice!=3);
}

void fileOperationsMenu(){
    int choice;
    do{
        system("CLS");
        cout << "\n=== File Operations ===\n";
        cout << "1. Save Parcel Data to File\n";
        cout << "2. Load Parcel Data from File\n";
        cout << "3. Back to Main Menu\n";
        cout << "Choice: ";

        cin>> choice;


        switch(choice){
            case 1: saveToFile(head);
            system("pause");
            system("CLS");
            break;
            case 2: loadFromFile(head);
            system("pause");
            system("CLS");
            break;
            case 3: cout <<"Returning to Main Menu...\n";
            system("pause");
            system("CLS");
            break;
            default: cout<<"Invalid choice\n";
            system("pause");
            system("CLS");
        }
    }while(choice!=3);
}

int main() {
    int choice;
    do {
        cout << "\n=== Main Menu ===\n";
        cout << "1. Book a Parcel\n";
        cout << "2. Display Options\n";
        cout << "3. Update Parcel Status\n";
        cout << "4. Cancel Booking\n";
        cout << "5. Revenue and Statistics\n";
        cout << "6. File Operations\n";
        cout << "7. Track a Parcel\n";
        cout << "8. Exit\n";
        cout << "Choice: ";
        cin >> choice;
        system("CLS");
        
        switch (choice) {
            case 1: bookParcel(head);
            system("pause");
            system("CLS");
            break;
            case 2: displayOptionsMenu();
            break;

            case 3: updateStatusMenu();
            break;

            case 4: cancelBooking(head);
            system("CLS"); 
            break;
            case 5: displayTotalRevenue(head);
            system("pause");
            system("CLS"); 
            break;
            case 6: fileOperationsMenu();
            system("CLS"); 
            break;
            case 7: trackParcelByID(head);
            system("pause");
            system("CLS");
            break;
            case 8: cout << "Exiting...\n";
            system("CLS"); 
            break;
            default: cout << " Invalid choice.\n";
            system("pause");
            system("CLS");
        }
    } while (choice != 8);

    return 0;
}
