#include <stdio.h>
#include <stdlib.h>
#include <time.h> 
#include <stdbool.h> 
#include <string.h> 
#include <sys/stat.h> // allows use of mkdir()
#include <dirent.h> // for checking directories

// initialise all functions in order to have them in descending order with main() at the top
void startup(void) ; 
void get_time(char * current_time) ;
void check_year(int current_year) ;
void make_year_folder(int year_num) ;
void make_month_file(int year, int month_num) ;
int days_in_month(int year, int month) ;
bool leap_year(int year) ;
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
    int year = 2026 ;
    printf("Leap Year? - %d\n", leap_year(year)) ;
    startup() ;
    hr() ;
    options() ;
    
    printf("--process ran--\n") ; //test
	return 0 ;
}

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

    // writes the input to the file that is pointed at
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
    if (!(file)) {
		file = fopen("last_folder_made.txt", "w") ;
		fprintf(file, "0000") ;
		fclose(file) ;
        file = fopen("last_folder_made.txt", "r") ;
    }
    
    fgets(year, 5, file ) ;
    fclose(file) ;
    int last_folder_made = (((year[0] - 48) * 1000) + ((year[1] - 48) * 100) + ((year[2] - 48) * 10) + (year[3] - 48)) ;
    printf("Folders were previously up to: %d\n", last_folder_made) ;
    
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

/// Makes a folder to contain each of the month text files
void make_year_folder(int year_num) {
	
	char year[10] ;
	sprintf(year, "Years/%d", year_num) ; 
    // checks whether to make a directory or not
    if (opendir(year) == NULL) {
	    int folder = mkdir(year, 0770 ) ;
    }
    
    // printf("got past null check %d\n", year_num) ; //test
	for (int i = 0; i < 12; i++) {
		
		make_month_file(year_num, i) ;
	}
    // printf("made all files %d\n", year_num) ; //test
}

/// Opening files not there and putting date numbers in them
void make_month_file(int year, int month_num) {
	
	char filepath[63] ;
	sprintf(filepath, "Years/%d/%s.txt", year, MONTHS[month_num]) ;
	
	if (!(fopen(filepath, "r"))) {
		FILE * file ;
		file = fopen(filepath, "w") ;
		int days = days_in_month(year, month_num) ;
		for (int i = 0; i < days; i++) {
			
			fprintf(file, "#%d.\n", i + 1) ;		
		}
		fclose(file) ;
    }
    // printf("%s\n", filepath) ; //test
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


/// Options Menu
void options(void) {

	bool is_closed = false ;

    // Keeps looping through the options menu until user inputs 4(is_closed == true)
	while (is_closed == false) {

        int options_input = 0 ;
        
		printf("Options:\n1. Calendar\n2. Day Planner\n3. Tasks\n4. Close\n") ;
		scanf("%i", &options_input) ;
        printf("\n\n\n") ;
        if (options_input == 1) {

            int calendar_input = 0 ;
        	bool calendar_exit = false ;
            while (calendar_exit == false) {

		        printf("1. Edit Calendar\n2. View Calendar\n3. Back\n") ;
		        scanf("%i", &calendar_input) ;
		        if (calendar_input == 1) { calendar_edit() ;} 
                else if(calendar_input == 2) { calendar_view() ;}
                else if(calendar_input == 3) { calendar_exit = true ;} 
                else { printf("That was not a valid input, please try again\n") ;}
        	}
        }

		else if (options_input == 2) {

            int day_planner_input = 0 ;
	        bool day_planner_exit = false ;
            while (day_planner_exit == false) {

                printf("1. Edit Day Planner\n2. View Day Planner\n3. Back\n") ;
                scanf("%i", day_planner_input) ;
                if (day_planner_input == 1) { day_planner();}
                else if (day_planner_input == 2) { day_planner();}
                else if (day_planner_input == 3) { day_planner_exit = true ;}
                else { printf("That was not a valid input, please try again\n") ;}
            }
		}

		else if (options_input == 3) {
			tasks() ;
		}

		else if (options_input == 4) {

            is_closed = true ;
		}

		else {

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