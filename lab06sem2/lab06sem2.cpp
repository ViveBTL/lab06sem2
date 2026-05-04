#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <list>
#include <vector>
#include <algorithm>
#include <iterator>

class Car {
private:
    std::string model;
    double* consumption;
    int maxSpeed;
    int power;

public:
    Car() : consumption(new double[3] {0.0, 0.0, 0.0}), maxSpeed(0), power(0) {}

    Car(const std::string& mdl, const double* cons, int spd, int pwr)
        : model(mdl), consumption(new double[3]), maxSpeed(spd), power(pwr) {
        for (int i = 0; i < 3; ++i)
            consumption[i] = cons[i];
    }

    ~Car() { delete[] consumption; }

    Car(const Car& other)
        : model(other.model), consumption(new double[3]), maxSpeed(other.maxSpeed), power(other.power) {
        for (int i = 0; i < 3; ++i)
            consumption[i] = other.consumption[i];
    }

    Car(Car&& other) noexcept
        : model(std::move(other.model)), consumption(other.consumption),
        maxSpeed(other.maxSpeed), power(other.power) {
        other.consumption = nullptr;
    }

    Car& operator=(const Car& other) {
        if (this == &other) return *this;
        delete[] consumption;
        model = other.model;
        consumption = new double[3];
        for (int i = 0; i < 3; ++i)
            consumption[i] = other.consumption[i];
        maxSpeed = other.maxSpeed;
        power = other.power;
        return *this;
    }

    Car& operator=(Car&& other) noexcept {
        if (this == &other) return *this;
        delete[] consumption;
        model = std::move(other.model);
        consumption = other.consumption;
        maxSpeed = other.maxSpeed;
        power = other.power;
        other.consumption = nullptr;
        return *this;
    }

    double mixedConsumption() const { return consumption[2]; }

    bool operator<(const Car& other) const {
        return mixedConsumption() < other.mixedConsumption();
    }

    friend std::ostream& operator<<(std::ostream& os, const Car& car) {
        os << car.model << " | " << car.consumption[0] << " / "
            << car.consumption[1] << " / " << car.consumption[2]
            << " | " << car.maxSpeed << " km/h | " << car.power << " hp";
        return os;
    }
};

std::list<Car> readCarsFromFile(const std::string& filename) {
    std::list<Car> cars;
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Cannot open " << filename << std::endl;
        return cars;
    }
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string model;
        double cons[3];
        int spd, pwr;
        if (iss >> model >> cons[0] >> cons[1] >> cons[2] >> spd >> pwr) {
            cars.emplace_back(model, cons, spd, pwr);
        }
    }
    in.close();
    return cars;
}

template <typename Container>
void printContainer(std::ostream& out, const Container& cont, const std::string& title) {
    out << "=== " << title << " ===" << std::endl;
    for (const auto& item : cont) {
        out << item << std::endl;
    }
    out << std::endl;
}

int main() {
    std::list<Car> cars = readCarsFromFile("input.txt");
    if (cars.empty()) {
        std::cerr << "No data loaded." << std::endl;
        return 1;
    }

    std::ofstream outFile("output.txt");
    if (!outFile.is_open()) {
        std::cerr << "Failed to create output.txt" << std::endl;
        return 1;
    }

    printContainer(outFile, cars, "Original list");

    std::vector<Car> carVec(cars.size());
    std::copy(cars.begin(), cars.end(), carVec.begin());

    cars.sort();
    printContainer(outFile, cars, "After sorting by mixed consumption");

    printContainer(outFile, carVec, "Copied vector");

    outFile.close();

    double testCons[3] = { 4.2, 7.8, 5.9 };
    Car original("TestCar", testCons, 195, 130);
    Car copied = original;
    Car moved = std::move(original);
    std::cout << "Copied : " << copied << std::endl;
    std::cout << "Moved  : " << moved << std::endl;

    return 0;
}
