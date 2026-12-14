#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <stdbool.h> 
#include <string.h> 
#include <sys/stat.h> // allows use of mkdir()
#include <dirent.h> // for checking directories

#include "startup.h"

// initialise all functions in order to have them in descending order with main() at the top 
void options(void) ;
void calendar_edit(void) ;
void calendar_view(void) ;
void day_planner(void) ;
void tasks(void) ;
void make_filepath(char * filepath) ;
void hr() ; // horizontal rule like in HTML

// arrays which will not change (months)
const char MONTHS[][10] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"} ;
const int MONTH_DATES[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31} ;
const char BREAK[] = "--------------------------------------------" ;


/// Loads initial functions
int main(void) {
    
    hr() ;
    startup() ;
    
    hr() ;
    options() ;
    
    printf("--process ran--\n") ; //test
	return 0 ;
}


/// Options Menu
void options(void) {

	bool is_closed = false ;

    // Keeps looping through the options menu until user inputs 4 (is_closed == true)
	while (is_closed == false) {

        int options_input = 0 ;
		printf("Options:\n1. Calendar\n2. Day Planner\n3. Tasks\n4. Close\n") ;
        
		scanf("%i", &options_input) ;
        printf("\n\n\n") ;
        hr() ;
        
		switch (options_input) {
			case 1:
				int calendar_input = 0 ;
        		bool calendar_exit = false ;
         	  	while (calendar_exit == false) {

		  			printf("1. Edit Calendar\n2. View Calendar\n3. Back\n") ;
				   	scanf("%i", &calendar_input) ;
					switch (calendar_input) {
						case 1:
							calendar_edit() ;
							break ;
						case 2:
							calendar_view() ;
							break ;
						case 3:
							calendar_exit = true ;
							break ;
						default:
							printf("That was not a valid input, please try again\n") ;
					}
					break ;
				}
			case 2:
				int day_planner_input = 0 ;
	        	bool day_planner_exit = false ;
            	while (day_planner_exit == false) {

                	printf("1. Edit Day Planner\n2. View Day Planner\n3. Back\n") ;
               		scanf("%i", &day_planner_input) ;
					switch (day_planner_input) {
						case 1:
							day_planner() ;
							break ;
						case 2:
							day_planner() ;
							break ;
						case 3:
							day_planner_exit = true ;
							break ;
						default:
							printf("That was not a valid input, please try again\n") ;
					}
					break ;
				}
			case 3:
				tasks() ;
				break ;
			case 4:
				is_closed = true ;
				break ;
			default:
				printf("That was not a valid input, please try again\n") ;
		}
	}
}


void calendar_edit(void) {

    char filepath[64] ;
    char date_info[100];
    make_filepath(filepath) ;
    char user_input = 'o' ;
    bool in_loop = false ;
    
    int date = 2 ; 
    printf("Enter the day you want to edit: ") ;
    scanf("%d", &date) ;
    
    FILE * file ;
    file = fopen(filepath, "r") ;
    
    for (int i = 0; i < date; i++) {
        fseek(file, 3, SEEK_CUR) ;
        fgets(date_info, 99, file) ;
        printf("%s\n", date_info) ;
    }
    fclose(file) ;
    while ((user_input != 'n')) {
        printf("%s\n\nEdit(y/n): ", date_info) ;
        scanf("%c", &user_input) ;
        if (user_input == 'y') {
            printf("%s\r", date_info) ;
        }
        
    }
}
    
void calendar_view(void) {
   
    char filepath[64] ;
    make_filepath(filepath) ;
    
    FILE * file ;
    file = fopen(filepath, "r") ;
  
    fseek(file, 0, SEEK_END) ;
    int end_file = ftell(file) ;
    fseek(file, 0, SEEK_SET) ;
    
    char month_data[end_file + 1] ;
    month_data[end_file + 1] = '\0' ;
    fread(month_data, 1, end_file, file) ;
    for (int i = 0; i < end_file; i++) {
        printf("%c", month_data[i]) ;
    }
    fseek(file, 0, SEEK_SET) ;
    //fgets(month_data, 10, file) ;
    fclose(file) ;
    
}


void day_planner(void) {

    printf("Currently not working on") ;
}

/// Glorified To-Do-List
void tasks(void) {

}

void make_filepath(char * filepath) {
    
    int year, month ;
    printf("Input the year you want: ") ;
    scanf("%i", &year) ;
    printf("Input the number for the month you want: ") ;
    scanf("%i", &month) ;
    printf("\n") ;
    sprintf(filepath, "Years/%i/%s.txt", year, MONTHS[month - 1]) ;
}

void hr(void) {
    
    printf("%s\n\n", BREAK) ;   
}