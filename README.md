# Parcel Management System

A console-based Parcel Management System developed in C++ for managing parcel bookings, tracking, and delivery operations. This project demonstrates the use of linked lists and file handling in Data Structures and Algorithms.

## Features

### Core Functionality
- **Book Parcels**: Create new parcel bookings with automatic tracking ID generation
- **Track Parcels**: Search and view detailed information about any parcel using its tracking ID
- **Update Status**: Update parcel status individually or in bulk
- **Cancel Bookings**: Remove parcel bookings from the system
- **Display Options**: View parcels with various filtering options
- **Revenue Tracking**: Calculate total revenue generated from delivery charges
- **File Operations**: Save and load parcel data to/from text files

### Service Types
- **Normal Service**: 300 Rs per kilogram
- **Fast Service**: 300 Rs per kilogram + 200 Rs additional charge

### Display Filters
1. Display all parcels
2. Filter by receiver city
3. Display same-city parcels (sender and receiver in the same city)
4. Filter by sender name
5. Display parcels in transit

### Status Management
- Individual status update by tracking ID
- Bulk status update by:
  - Receiver city
  - Sender name

## Requirements

- **Compiler**: C++ compiler (GCC, MinGW, or MSVC)
- **Operating System**: Windows (uses Windows-specific commands like `system("CLS")`)
- **Standard Library**: C++ Standard Library (iostream, fstream, string, iomanip)

## Installation & Compilation

### Windows (using MinGW/GCC)
```bash
g++ -o ProjectDsaLab ProjectDsaLab.cpp
```

### Windows (using MSVC)
```bash
cl ProjectDsaLab.cpp /Fe:ProjectDsaLab.exe
```

### Run the Program
```bash
./ProjectDsaLab.exe
```
or
```bash
ProjectDsaLab.exe
```

## Usage

### Main Menu Options

1. **Book a Parcel**
   - Enter receiver and sender details
   - Enter parcel weight and cost
   - Choose service type (Normal/Fast)
   - System automatically generates a tracking ID

2. **Display Options**
   - View all parcels or use filters to find specific parcels
   - Filter by city, sender, or same-city deliveries

3. **Update Parcel Status**
   - Update individual parcel status by tracking ID
   - Bulk update status for multiple parcels

4. **Cancel Booking**
   - Remove a parcel booking using its tracking ID

5. **Revenue and Statistics**
   - View total revenue generated from all delivery charges

6. **File Operations**
   - Save current parcel data to `parcel_data.txt`
   - Load previously saved parcel data

7. **Track a Parcel**
   - Enter tracking ID to view complete parcel details and status

8. **Exit**
   - Exit the application

## Data Structure

The application uses a **Singly Linked List** to store parcel information:

```cpp
struct Parcel {
    int trackingID;
    string receiverName, receiverCity, receiverAddress;
    string senderName, senderCity, status;
    float weight;
    int deliveryCharges, cost, totalAmount;
    Parcel* next;
};
```

## File Format

Parcel data is stored in `parcel_data.txt` in CSV format:
```
trackingID,receiverName,receiverCity,receiverAddress,senderName,senderCity,status,weight,deliveryCharges,cost,totalAmount
```

Example:
```
1001,Danish,Lahore,house,Ali,Karachi,Arrived AT warehouse,1,300,1000,1300
```

## Project Structure

```
DSA LAB PROJECT/
├── Source code/
│   ├── ProjectDsaLab.cpp    # Main source code
│   ├── ProjectDsaLab.exe    # Compiled executable
│   └── parcel_data.txt      # Data storage file
├── Documentation.docx        # Project documentation
├── Report.docx              # Project report
├── User Manual.docx         # User manual
└── README.md                # This file
```

## Key Functions

- `bookParcel()` - Creates a new parcel booking
- `trackParcelByID()` - Displays detailed parcel information
- `displayFiltered()` - Shows parcels with optional filters
- `changeStatus()` - Updates individual parcel status
- `changeStatusInBulk()` - Updates multiple parcels at once
- `cancelBooking()` - Removes a parcel from the system
- `saveToFile()` - Saves all parcel data to file
- `loadFromFile()` - Loads parcel data from file
- `displayTotalRevenue()` - Calculates and displays total revenue

## Notes

- Tracking IDs start from 1000 and auto-increment
- Default status for new parcels is "BOOKED"
- The system automatically maintains tracking ID continuity when loading from file
- All monetary values are in Pakistani Rupees (Rs)
- The application uses Windows console commands (`system("CLS")` and `system("pause")`)

## Status Types

Common parcel statuses include:
- `BOOKED` - Parcel has been booked
- `In Transit` - Parcel is being transported
- `Out For Delivery` - Parcel is out for delivery
- `Arrived at Warehouse` - Parcel has arrived at warehouse
- `Delivered` - Parcel has been delivered

## License

This project is developed as part of a DSA Lab assignment.

## Author

Developed for Data Structures and Algorithms Lab Project.
