#include <iostream>
#include <vector>
using namespace std;

class Vehicle {
protected:
    string plateNumber;
    string type;

public:
    Vehicle(string plate, string t) {
        plateNumber = plate;
        type = t;
    }

    string getPlate() {
        return plateNumber;
    }

    string getType() {
        return type;
    }
};

class Car : public Vehicle {
public:
    Car(string plate) : Vehicle(plate, "Car") {}
};

class Bike : public Vehicle {
public:
    Bike(string plate) : Vehicle(plate, "Bike") {}
};

class ParkingSlot {
private:
    int slotNumber;
    bool occupied;
    Vehicle* vehicle;

public:
    ParkingSlot(int num) {
        slotNumber = num;
        occupied = false;
        vehicle = nullptr;
    }

    bool isOccupied() {
        return occupied;
    }

    void parkVehicle(Vehicle* v) {
        vehicle = v;
        occupied = true;
    }

    string getPlate() {
        if (vehicle != nullptr)
            return vehicle->getPlate();
        return "";
    }

    void removeVehicle() {
        if (vehicle != nullptr) {
            delete vehicle;
        }
        vehicle = nullptr;
        occupied = false;
    }

    string getDetails() {
        if (occupied) {
            return "Slot " + to_string(slotNumber) + " : " + vehicle->getType() + " (" + vehicle->getPlate() + ")";
        }
        return "Slot " + to_string(slotNumber) + " : Empty";
    }
};

class ParkingLot {
private:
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
                cout << "Vehicle parked successfully" << endl;
                return;
            }
        }
        cout << "Parking full" << endl;
        delete v;
    }

    void removeVehicle() {
        string plate;
        cout << "Enter plate number: ";
        cin >> plate;

        for (auto &slot : slots) {
            if (slot.isOccupied() && slot.getPlate() == plate) {
                slot.removeVehicle();
                cout << "Vehicle removed" << endl;
                return;
            }
        }

        cout << "Vehicle not found" << endl;
    }

    void display() {
        cout << endl;
        cout << "Parking Status" << endl;

        for (auto &slot : slots) {
            cout << slot.getDetails() << endl;
        }
    }
};

int main() {
    ParkingLot lot(5);
    int choice;

    while (true) {
        cout << endl;
        cout << "1. Park Car" << endl;
        cout << "2. Park Bike" << endl;
        cout << "3. Remove Vehicle" << endl;
        cout << "4. Show Parking Slots" << endl;
        cout << "5. Exit" << endl;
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
            lot.removeVehicle();
        }
        else if (choice == 4) {
            lot.display();
        }
        else if (choice == 5) {
            break;
        }
        else {
            cout << "Invalid choice" << endl;
        }
    }

    return 0;
}