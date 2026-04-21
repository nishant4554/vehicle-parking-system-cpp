#include <iostream>
#include <vector>
using namespace std;

// -------- Vehicle Class --------
class Vehicle {
protected:
    string plateNumber;
    string type;

public:
    Vehicle(string plate, string t) {
        plateNumber = plate;
        type = t;
    }

    string getPlate() { return plateNumber; }
    string getType() { return type; }
};

// -------- Derived Classes --------
class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate, "Car") {}
};

class Bike : public Vehicle {
public:
    Bike(string plate) : Vehicle(plate, "Bike") {}
};

// -------- Parking Slot --------
class ParkingSlot {
    int slotNumber;
    bool occupied;
    Vehicle* vehicle;

public:
    ParkingSlot(int num) {
        slotNumber = num;
        occupied = false;
        vehicle = NULL;
    }

    bool isOccupied() { return occupied; }

    void parkVehicle(Vehicle* v) {
        vehicle = v;
        occupied = true;
    }

    void removeVehicle() {
        vehicle = NULL;
        occupied = false;
    }

    string getDetails() {
        if (occupied)
            return "Slot " + to_string(slotNumber) + " → " + vehicle->getType() + " (" + vehicle->getPlate() + ")";
        else
            return "Slot " + to_string(slotNumber) + " → Empty";
    }
};

// -------- Parking Lot --------
class ParkingLot {
    vector<ParkingSlot> slots;

public:
    ParkingLot(int size) {
        for (int i = 1; i <= size; i++) {
            slots.push_back(ParkingSlot(i));
        }
    }

    void park(Vehicle* v) {
        for (auto &slot : slots) {
            if (!slot.isOccupied()) {
                slot.parkVehicle(v);
                cout << "✅ Vehicle parked successfully\n";
                return;
            }
        }
        cout << "❌ Parking Full!\n";
    }

    void remove() {
        string plate;
        cout << "Enter plate number: ";
        cin >> plate;

        for (auto &slot : slots) {
            if (slot.isOccupied() && slot.getDetails().find(plate) != string::npos) {
                slot.removeVehicle();
                cout << "🚗 Vehicle removed\n";
                return;
            }
        }
        cout << "❌ Vehicle not found\n";
    }

    void display() {
        cout << "\n--- Parking Status ---\n";
        for (auto &slot : slots) {
            cout << slot.getDetails() << endl;
        }
    }
};

// -------- Main --------
int main() {
    ParkingLot lot(5); // 5 slots

    int choice;
    while (true) {
        cout << "\n1. Park Car\n2. Park Bike\n3. Remove Vehicle\n4. Show Slots\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string plate;
            cout << "Enter plate number: ";
            cin >> plate;
            Vehicle* car = new Car(plate);
            lot.park(car);
        }
        else if (choice == 2) {
            string plate;
            cout << "Enter plate number: ";
            cin >> plate;
            Vehicle* bike = new Bike(plate);
            lot.park(bike);
        }
        else if (choice == 3) {
            lot.remove();
        }
        else if (choice == 4) {
            lot.display();
        }
        else if (choice == 5) {
            break;
        }
        else {
            cout << "Invalid choice\n";
        }
    }

    return 0;
}