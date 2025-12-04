#include<stdio.h>

double calculaterepayment(double loan,double i,int y){
	if(y==0 || loan<=0){
		return 0;
	}
	int installment=30000;
	double remainingloan=loan-installment;
	if(remainingloan<0){
		remainingloan=0;
	}
	remainingloan=remainingloan+(remainingloan*i);
	
	printf("%d year:%.2lf loan\n",y,remainingloan);
	
	double value=calculaterepayment(remainingloan,i,y-1);
	return installment+value;
}
int main(){
	int l=100000;
	double inter=0.05;
	int year=3;
	
	double totalpaid=calculaterepayment(l,inter,year);
    printf("Total repayment over %d years = %.2lf\n",year,totalpaid);
	return 0;
}
