#include<stdio.h>
#include<string.h>

struct Student{
	char name[50];
	int age;
	float grade;
};

int main(){
	struct Student student1;
	strcpy(student1.name,"Nguyen Van A");
	student1.age = 19;
	student1.grade = 7.9;
	
	printf("Ten hoc sinh: %s\n",student1.name);
	printf("Tuoi: %d\n",student1.age);
	printf("Diem TB: %.2f",student1.grade);
	
	return 0;
}
