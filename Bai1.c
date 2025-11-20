#include<stdio.h>
#include<string.h>

struct Car{
	char model[100];
	int year;
	float price;
};
int main(){
	struct Car myCar;
	strcpy(myCar.model,"Mer");
	myCar.year = 2000;
	myCar.price = 500000000;
	
	printf("Model: %s\n",myCar.model);
	printf("Nam sx: %d\n",myCar.year);
	printf("Gia: %.0f\n",myCar.price);
	
	return 0;
}
