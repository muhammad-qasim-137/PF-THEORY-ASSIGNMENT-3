#include <stdio.h>
#include <string.h>
struct employee{
	int ID;
	char name[100];
	char designation[100];
	int salary;
};
void display(struct employee e[], int n){
	for(int x=0;x<n;x++){
		printf("\nID\tNAME\tDESIGNATION\tSALARY");
		printf("\n%d\t%s\t%s\t%d",	 e[x].ID , e[x].name , e[x].designation , e[x].salary);
	}}
void highestsalary(struct employee e[], int n){
	int highest=0;
	for(int x=0;x<n;x++){
		if(highest < e[x].salary){highest = e[x].salary;}
	}printf("\nhighest salary is:	%d",highest);
}
void searchemployee(struct employee e[], int n){
	printf("\n IF SEARCH BY ID, PRESS 1, IF SEARCH BY NAME,PRESS 2:	");
	int choice;
	scanf("%d",&choice);
	if(choice == 1){
		printf("enter id:	");
		int search;
		scanf("%d",&search);
		for(int x=0;x<n;x++){
			if(e[x].ID==search){printf("\nEMPLOYEE DATA FOUND: %d\t%s\t%s\t%d",	 e[x].ID , e[x].name , e[x].designation , e[x].salary);}
		}	
	}else if(choice==2){
		printf("enter name with correct wording:	");
		char search[100];
		scanf("%s",search);
		for(int x=0;x<n;x++){
			if (strcmp(e[x].name, search) == 0){printf("\nEMPLOYEE DATA FOUND: %d\t%s\t%s\t%d",	 e[x].ID , e[x].name , e[x].designation , e[x].salary);}
		

		}}}
int main(){
	int n;
	printf("how many employees?:	");
	scanf("%d",&n);
	struct employee e[n];
	for(int x=0 ; x<n ; x++){
		printf("enter ID, name, designation and the salary of employee #%d	",x+1);
		scanf("%d %s %s %d", &e[x].ID , e[x].name , e[x].designation , &e[x].salary);
	}
	 display(e, n);
	 highestsalary(e, n);
	 searchemployee( e,  n);
}
//To add a 10% bonus, you just check each employee’s salary and, if it’s below 50,000, 
//increase it by 10%. Because the employee list is passed by reference, 
//the updated salaries are automatically applied to the original records.