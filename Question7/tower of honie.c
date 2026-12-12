/*Name: Khairulnisa
Roll#: 26K-0025
Section: BAI_1A
Course: Programming Fundamentals
Question7: tower of hanoi*/

#include<stdio.h>
#include<string.h>

void towerOFHonie(int n, char source, char helper, char destination){
if(n==1){
    printf("Disk %d from %c to %c\n", n,source,destination);
    return ;
}
    towerOFHonie(n-1, source, destination, helper);
    printf("Disk %d from %c to %c\n", n,source,destination);
    towerOFHonie(n-1, helper, source, destination);
}
int main(){
    int n;
    printf("ENter a value for number of disks");
    scanf("%d", &n);   
    towerOFHonie(n, 'S', 'H', 'D');
    return 0;
}
