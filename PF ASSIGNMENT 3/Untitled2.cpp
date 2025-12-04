#include <stdio.h>

void fuelcalc(int fuel, int consump, int recharge, int solarcharge,int currentplanet, int nplanets) {

    // base cases = fuel finished or journey done
    if (fuel <= 0) {
        printf("low fuel, could not reach currentplanet %d.\n", currentplanet);
        return;}
    if (currentplanet > nplanets) {
        printf("all planets visited.\n");
        return;}

    fuel = fuel - consump;
    fuel = fuel + recharge;
// solar recharge every 4th currentplanet
    if (currentplanet % 4 == 0) {fuel = fuel + solarcharge;}
    fuelcalc(fuel, consump, recharge, solarcharge, currentplanet + 1, nplanets);
}

int main() {
    int initialFuel,consump,recharge,solarcharge,nplanets;
	printf("ENTER INITIAL FUEL, CONSUMPTION, RECHARGE BY GRAVITY, RECHARGE BY SOLAR, AND THE NUMBER OF PLANETS\n");
	scanf("%d %d %d %d %d", &initialFuel,&consump,&recharge,&solarcharge,&nplanets);
    fuelcalc(initialFuel, consump, recharge, solarcharge, 1, nplanets);

    return 0;
}
