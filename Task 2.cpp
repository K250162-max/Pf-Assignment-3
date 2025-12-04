#include<stdio.h>

int calculatefuel(int fuel, int consumption, int recharge, int solarbonus, int planet, int totalplanets){
	if(planet>totalplanets || fuel<=0){
		return 0;
	}
    fuel=fuel-consumption;
	fuel=fuel+recharge;
	if(planet%4==0){
		fuel=fuel+solarbonus;
	}
	printf("planet %d:Remaining fuel:%d\n",planet,fuel);
    return calculatefuel(fuel,consumption,recharge,solarbonus,planet+1,totalplanets);
}
int main(){
	int f=100000;
	int c=100;
	int rec=10;
	int s=1000;
	int pl=1;
	int topl=16;
	
	int final_fuel=calculatefuel(f,c,rec,s,pl,topl);
	printf("Remaining after covering all planets:%d",final_fuel);
	return 0;
}
