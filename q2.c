#include <stdio.h>

void calculateFuel(int fuel, int consumption, int recharge, int solarRecharge, int Planet, int totalPlanets) {
    if (fuel <= 0) {    // base case: fuel depleted
        printf("Planet %d: Remaining Fuel = 0\n", Planet);
        printf("Mission Failed — the spacecraft cant go any further!\n");
        return;
    }

    if (Planet > totalPlanets) { // all planets visited
        printf("Mission successful!! All planets visited.\n");
        return;
    }

    // Consume fuel to reach this planet
    fuel -= consumption;

    if (fuel <= 0) {   // after consumption check
        printf("Planet %d: Remaining Fuel = 0\n", Planet);
        printf("Mission Failed — the spacecraft cant go any further!\n");
        return;
    }
    // Recharge fuel at planet
    fuel += recharge;

    // Solar recharge every 4th planet
    if (Planet % 4 == 0) {
        fuel += solarRecharge;
    }

    printf("Planet %d: Fuel remaining = %d\n", Planet, fuel);

    // Recursive call 
    calculateFuel(fuel, consumption, recharge, solarRecharge, Planet + 1, totalPlanets);
}

int main() {
    int fuel = 5000;
    int consumption = 100;
    int recharge = 35;
    int solarRecharge = 45;
    int totalPlanets = 12;

    calculateFuel(fuel, consumption, recharge, solarRecharge, 1, totalPlanets);

    return 0;
}
