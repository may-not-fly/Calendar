#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <dirent.h>

#include "startup.h"

void startup(void) ;
void get_time(char * current_time) ;
void check_year(int current_year) ;
void make_year_folder(int year_num) ;
void make_month_file(int year, int month_num) ;
int days_in_month(int year, int month) ;
bool leap_year(int year) ;


// arrays which will not change (months)


/// Calls functions for checking whether newer calendar folders and files need to be made
void startup(void) {
    
    char current_time[25] ; // initialises string which will contain the full time and date
    get_time(current_time) ; // puts time and date into string
    printf("time:%s\n", current_time) ; // tells the user the full time and date
    
    int current_year = (((current_time[20] - 48) * 1000) + ((current_time[21] - 48) * 100) + ((current_time[22] - 48) * 10) + (current_time[23] - 48)) ;
    check_year(current_year) ;
}

/// Gets system time
void get_time(char * current_time) {

    // gets the current time
    time_t laptop_time ; 
    time(&laptop_time) ; 

    // stores the input in a file
    FILE * file ;
    file = fopen("time.txt", "w") ; 
    fprintf(file, ctime(&laptop_time)) ; 
    fclose(file) ;

    // reads the time into the variable
	file = fopen("time.txt", "r") ;
	fgets(current_time, 25, file ) ;
    fclose(file) ;
    
    
}

/// Checks whether you have at least two years of calendar left to work with
/// and if not makes more
void check_year(int current_year) {
    
    char year[5] ;
    FILE * file ;
    file = fopen("last_folder_made.txt", "r") ;
    
    // checks whether there is previous folder history
    if (!(file)) {
		file = fopen("last_folder_made.txt", "w") ;
		fprintf(file, "0000") ;
		fclose(file) ;
        file = fopen("last_folder_made.txt", "r") ;
    }
    
    fgets(year, 5, file ) ;
    fclose(file) ;
    int last_folder_made = (((year[0] - 48) * 1000) + ((year[1] - 48) * 100) + ((year[2] - 48) * 10) + (year[3] - 48)) ; // makes the string an int
    printf("Folders were previously up to: %d\n", last_folder_made) ;
    
    // makes a years folder if there isn't one
    if (opendir("Years") == NULL) {
	    int folder = mkdir("Years", 0770 ) ;
    }
    
    if (last_folder_made == 0000) { 
        for (int i = 0; i < 3; i++) {
         
            int var_year = current_year + i ;
            make_year_folder(var_year) ;
            file = fopen("last_folder_made.txt", "w") ;
            fprintf(file, "%d", var_year) ;
            fclose(file) ;
        }
    }
    else if (last_folder_made < (current_year + 2)) {
        for (int i = 0; i < (current_year - last_folder_made) + 3; i++) {    // for loop makes folders until it catches up to current year + 2
           
            int var_year = last_folder_made + i ;
            make_year_folder(var_year) ;
            file = fopen("last_folder_made.txt", "w") ;
            fprintf(file, "%d",var_year) ;
            fclose(file) ;
        } 
    }
    
    file = fopen("last_folder_made.txt", "r") ;
    fgets(year, 5, file ) ;
    fclose(file) ;
    last_folder_made = (((year[0] - 48) * 1000) + ((year[1] - 48) * 100) + ((year[2] - 48) * 10) + (year[3] - 48)) ;
    printf("Folders created up to: %d\n", last_folder_made) ;
}

/// Makes a folder for each year missing
void make_year_folder(int year_num) {
	
	char year[10] ;
	sprintf(year, "Years/%d", year_num) ; 
    
    // checks whether to make a directory or not
    if (opendir(year) == NULL) {
	    int folder = mkdir(year, 0770 ) ;
    }
    
	for (int i = 0; i < 12; i++) {
		
		make_month_file(year_num, i) ;
	}
}

/// Opening files not there and putting date numbers in them
void make_month_file(int year, int month_num) {
	
	char filepath[63] ;
	sprintf(filepath, "Years/%d/%s.txt", year, MONTHS[month_num]) ;
	
    // checks whether the file exists and if not makes the file
	if (!(fopen(filepath, "r"))) {
		FILE * file ;
		file = fopen(filepath, "w") ;
		int days = days_in_month(year, month_num) ;
		for (int i = 0; i < days; i++) {
			
			fprintf(file, "#%d.\n", i + 1) ;		
		}
		fclose(file) ;
    }
}

int days_in_month(int year, int month) {
	
	int days ;
	if (month == 1) {
		
		if (leap_year(year)) {days = 29 ;}
		else {days = MONTH_DATES[month] ;}
	}
	else {days = MONTH_DATES[month] ;}
	
	return days ;
}


/// Checks whether its a leap year
bool leap_year(int year) {
    
	if ((year % 4) == 0) {
        
        if ((year % 100) == 0) {
            
            if ((year % 400) == 0) {
                return true ;
            }
            return false ;
        }
        return true ;
    }
    return false ;
}