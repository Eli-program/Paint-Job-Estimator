#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <limits>

using namespace std;

const int SQUARE_FEET_PER_GALLON = 110;
const int HOURS_PER_GALLON = 8;
const double LABOR_CHARGE_PER_HOUR = 25.0;

void getRoomData(int& numberOfRooms, double& pricePerGallon, vector<double>& wallSpace);
double sumWallSpace(const vector<double>& wallSpace);
int calculateGallonsRequired(double totalWallSpace);
int calculateHoursRequired(int gallonsRequired);
double calculatePaintCost(int gallonsRequired, double pricePerGallon);
double calculateLaborCharges(int hoursRequired);
double calculateTotalCost(double paintCost, double laborCharges);

int main() {
    cout << fixed << setprecision(2);

    int numberOfRooms = 0;
    double pricePerGallon = 0.0;

    // Read and validate number of rooms
    while (true) {
        cout << "Enter the number of rooms to be painted: ";
        if (cin >> numberOfRooms && numberOfRooms > 0) break;
        cout << "Please enter a positive integer for number of rooms.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<double> wallSpace(numberOfRooms);
    getRoomData(numberOfRooms, pricePerGallon, wallSpace);

    double totalWallSpace = sumWallSpace(wallSpace);
    int gallonsRequired = calculateGallonsRequired(totalWallSpace);
    int hoursRequired = calculateHoursRequired(gallonsRequired);
    double paintCost = calculatePaintCost(gallonsRequired, pricePerGallon);
    double laborCharges = calculateLaborCharges(hoursRequired);
    double totalCost = calculateTotalCost(paintCost, laborCharges);

    cout << "\nEstimate:\n";
    cout << "Total wall space: " << totalWallSpace << " sq ft\n";
    cout << "Gallons of paint required: " << gallonsRequired << '\n';
    cout << "Hours of labor required: " << hoursRequired << '\n';
    cout << "Cost of the paint: $" << paintCost << '\n';
    cout << "Labor charges: $" << laborCharges << '\n';
    cout << "Total cost of the paint job: $" << totalCost << '\n';

    return 0;
}

void getRoomData(int& numberOfRooms, double& pricePerGallon, vector<double>& wallSpace) {
    // Read and validate price per gallon
    while (true) {
        cout << "Enter the price of paint per gallon: $";
        if (cin >> pricePerGallon && pricePerGallon > 0.0) break;
        cout << "Please enter a positive price.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Read and validate wall space for each room
    for (int i = 0; i < numberOfRooms; ++i) {
        while (true) {
            cout << "Enter square feet of wall space for room " << (i + 1) << ": ";
            if (cin >> wallSpace[i] && wallSpace[i] >= 0.0) break;
            cout << "Please enter a nonnegative number for wall space.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double sumWallSpace(const vector<double>& wallSpace) {
    double total = 0.0;
    for (double s : wallSpace) total += s;
    return total;
}

int calculateGallonsRequired(double totalWallSpace) {
    if (totalWallSpace <= 0.0) return 0;
    return static_cast<int>(ceil(totalWallSpace / SQUARE_FEET_PER_GALLON));
}

int calculateHoursRequired(int gallonsRequired) {
    return gallonsRequired * HOURS_PER_GALLON;
}

double calculatePaintCost(int gallonsRequired, double pricePerGallon) {
    return gallonsRequired * pricePerGallon;
}

double calculateLaborCharges(int hoursRequired) {
    return hoursRequired * LABOR_CHARGE_PER_HOUR;
}

double calculateTotalCost(double paintCost, double laborCharges) {
    return paintCost + laborCharges;
}