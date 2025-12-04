#include <stdio.h>
#include <stdbool.h>


bool calculateFuel(int fuel, int consumption, int recharge, int solarBonus, 
                   int planet, int totalPlanets, int gravitationalZones[]) {

    if (fuel < 0) {
        printf("Planet %d: Mission Failed! Fuel exhausted before reaching planet.\n", planet);
        return false;
    }

    if (planet > totalPlanets) {
        printf("\n Mission Successful! All %d planets visited with fuel remaining: %d\n", 
               totalPlanets, fuel);
        return true;
    }

    printf("Planet %d: Starting fuel = %d", planet, fuel);
    

    fuel -= consumption;
    printf(", After consumption = %d", fuel);
    
    
    if (fuel < 0) {
        printf("\n? Planet %d: Mission Failed! Not enough fuel for consumption.\n", planet);
        return false;
    }
    
    
    if (gravitationalZones[planet - 1] == 1) {
        fuel += recharge;
        printf(", After gravitational recharge (+%d) = %d", recharge, fuel);
    }
    
  
    if (planet % 4 == 0) {
        fuel += solarBonus;
        printf(", After solar bonus (+%d) = %d", solarBonus, fuel);
    }
    
  
    printf(" | Fuel Remaining = %d\n", fuel);
    
    
    return calculateFuel(fuel, consumption, recharge, solarBonus, 
                        planet + 1, totalPlanets, gravitationalZones);
}


int calculateFuelV2(int fuel, int consumption, int recharge, int solarBonus, 
                    int planet, int totalPlanets, int gravitationalZones[]) {
    
 
    if (planet > totalPlanets) {
        return fuel;
    }
    
  
    if (fuel <= 0) {
        return -1; 
    }
    
    
    printf("Planet %d: ", planet);
    
   
    fuel -= consumption;
    if (fuel < 0) {
        printf("Mission Failed! Fuel exhausted during consumption.\n");
        return -1;
    }
    printf("After consumption: %d", fuel);
    
   
    if (gravitationalZones[planet - 1] == 1) {
        fuel += recharge;
        printf(" | After gravitational recharge: %d", fuel);
    }
    
   
    if (planet % 4 == 0) {
        fuel += solarBonus;
        printf(" | After solar recharge: %d", fuel);
    }
    
    printf(" | Total remaining: %d\n", fuel);
    
   
    return calculateFuelV2(fuel, consumption, recharge, solarBonus, 
                          planet + 1, totalPlanets, gravitationalZones);
}


void runSimulation(int initialFuel, int consumption, int recharge, 
                   int solarBonus, int totalPlanets, int gravitationalZones[]) {
    
    printf("\nSPACECRAFT FUEL SIMULATION:  \n");
    printf("Initial Fuel: %d\n", initialFuel);
    printf("Fuel per planet: %d\n", consumption);
    printf("Gravitational recharge: %d (at marked planets)\n", recharge);
    printf("Solar bonus (every 4th planet): %d\n", solarBonus);
    printf("Total planets to visit: %d\n", totalPlanets);
    
    printf("\nGravitational zones (1=has recharge): ");
    int i;
    for ( i = 0; i < totalPlanets; i++) {
        printf("Planet %d: %d  ", i + 1, gravitationalZones[i]);
    }
    printf("\n\n");
    
   
    bool success = calculateFuel(initialFuel, consumption, recharge, solarBonus, 
                                1, totalPlanets, gravitationalZones);
    
    if (success) {
        printf("\n Mission Status: COMPLETED SUCCESSFULLY\n");
    } else {
        printf("\n Mission Status: FAILED - Insufficient fuel\n");
    }
}


void interactiveSimulation() {
    printf("\n INTERACTIVE SPACECRAFT SIMULATION:  \n");
    
    int initialFuel, consumption, recharge, solarBonus, totalPlanets;
    
    printf("Enter initial fuel: ");
    scanf("%d", &initialFuel);
    
    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);
    
    printf("Enter gravitational recharge amount: ");
    scanf("%d", &recharge);
    
    printf("Enter solar bonus (every 4th planet): ");
    scanf("%d", &solarBonus);
    
    printf("Enter total number of planets: ");
    scanf("%d", &totalPlanets);
    
    int gravitationalZones[totalPlanets];
    printf("\nFor each planet, enter 1 if it has gravitational recharge, 0 otherwise:\n");
    int i;
    for ( i = 0; i < totalPlanets; i++) {
        printf("Planet %d: ", i + 1);
        scanf("%d", &gravitationalZones[i]);
    }
    
    runSimulation(initialFuel, consumption, recharge, solarBonus, 
                  totalPlanets, gravitationalZones);
}

int main() {
    printf("SPACE RESEARCH ORGANIZATION - FUEL TRACKING SYSTEM: \n");
    
   
    printf("\n Example 1: Basic Journey (8 planets): \n");
    int zones1[] = {0, 1, 0, 0, 1, 0, 1, 0}; 
    runSimulation(100, 15, 10, 20, 8, zones1);
    
  
    printf("\n Example 2: Challenging Journey (12 planets): \n");
    int zones2[] = {1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 0, 0};
    runSimulation(200, 25, 15, 30, 12, zones2);
    

    printf("\n Example 3: Short Journey (5 planets):  \n");
    int zones3[] = {0, 1, 0, 1, 0};
    runSimulation(80, 20, 12, 25, 5, zones3);
    
    
    
    return 0;
}
