
#include <algorithm>
#include <cmath>
# include <ctime>
#include <iostream>
# include <cstdlib>
#include <utility>
#include <fstream>
#include <bits/this_thread_sleep.h>
#include <ctime>
#include <array>
#include  <vector>


using namespace std;

string split(string s, const char separator, const int numberOfSplits, int returnIndex) {
    string splitArray[numberOfSplits]; // array to store the split words
    int count = 0;
    while (count < (numberOfSplits -1)) { // split words until number of splits is reached
        string removedPart;
        int splitCharPosition = s.find(separator); // find the position of the next delimiter
        for (int i = 0; i < splitCharPosition; i++) { // store all indexes in the string until the delimeter is reached
            removedPart  += s[i];
        }
        splitArray[count] = removedPart; // store the separated word in the array
        s.erase(0, splitCharPosition+1); // remove the checked indexes
        count++;
    }
    splitArray[numberOfSplits-1] = s; // Add the remaining word to array
    /*** loop through and print results
    for (int i = 0; i < numberOfSplits; i++) {
        cout << "Word number:" << i+1 << " " << splitArray[i] << endl;
    }***/

    // return a specif index
    return splitArray[returnIndex];
}

void display_habits() {
    fstream habitsFile;
    habitsFile.open("habits.txt", ios::in);
    string fileLine;
    int count = 0;

    // displaying habits line by line
    cout <<"----------------List of habits------------------" << endl;
    cout << "No Habit Name        Habit description" << endl;
    while (getline(habitsFile,fileLine)) {
        count++;
        // splitting the habit name and description
        string habitName = split(fileLine,*"@",3,0);
        string habitDescription = split(fileLine, *"@",3,1);

        // outputting the habit
        cout << count <<"  " << habitName<<"           " << habitDescription << endl;
    }
    if (count == 0) {
        cout << "No habits found! Create one now..." << endl;
    }
    cout << "-----------------End of display------------------" << endl;
    // wait 2 seconds
    this_thread::sleep_for((chrono::seconds(2)));
}

bool find_habit(string habit) {

    fstream habitsFile;
    habitsFile.open("habits.txt", ios ::in);
    if (habitsFile.is_open()) {
        string line;
        while (getline(habitsFile,line)) {
            if (habit == split(line,*"@",3,0)) {
                habitsFile.close();
                return true;
            }
        }
    }
    habitsFile.close();
    return false;
}

void create_habit() {
    string habit;
    string habitDescription;
    string habitFrequency;
    // displaying all habits
    display_habits();

    // wait 1 second
    this_thread::sleep_for((chrono::seconds(1)));

    // inputting new habit's data and storing the habit
    while (true) {
        cout << "Enter name of new habit: " << endl;
        cin >> habit;
        // change habit name to lowercase
        transform(habit.begin(),habit.end(), habit.begin(), ::tolower);


        cout << "Enter habit description: " << endl;
        cin >> habitDescription;
        while (true) {
            cout << "Enter habit frequency (D/W/M): " << endl;
            cin >> habitFrequency;
            // change habitFrequency to lowercase
            transform(habitFrequency.begin(),habitFrequency.end(), habitFrequency.begin(), ::tolower);
            // check habit frequency format
            if (habitFrequency != "d" && habitFrequency != "w" && habitFrequency != "m") {
                cout << "Habit must be:" << endl <<"D: Daily" << endl <<"W: Weekly" << endl <<"M: Monthly" << endl <<"Re enter your habit frequency!" << endl;
            }else {
                break;
            }
        }


        //check if habit exists
        if (find_habit(habit)) {
            cout << "Habit " << habit << " found! Please enter a new habit." << endl;
        }
        else {
            break;
        }
    }
    // creating the habit in the file
    fstream habitsFile;
    habitsFile.open("habits.txt", ios ::app);
    string line = habit + "@" + habitDescription + "@" + habitFrequency;
    if (habitsFile.is_open()) {
        habitsFile << line << endl;
    }
    habitsFile.close();
    cout <<"-------------------------------------------------------------" << endl;
    cout << "Habit " << habit << " has been successfully created" << endl;
    cout <<"-------------------------------------------------------------" << endl;


}

void mark_habit_as_complete() {
    // displays list of habits
    display_habits();

    // wait 1 second
    this_thread::sleep_for((chrono::seconds(1)));

    cout <<"Please enter habit to mark as complete: " << endl;
    string habit;
    cin >> habit;
    // change habit name to lowercase
    transform(habit.begin(),habit.end(), habit.begin(), ::tolower);

    cout <<"-------------------------------------------------------------" << endl;

    // find habit frequency
    if (find_habit(habit)) {
        string habitFrequency;
        fstream habitsFile;
        habitsFile.open("habits.txt", ios ::in);

        if (habitsFile.is_open()) {
            string line;
            while (getline(habitsFile,line)) {
                string fileHabit = split(line,*"@",3,0);
                if (fileHabit == habit) {
                    habitFrequency = split(line,*"@",3,2);
                    break;
                }
            }
        }
        habitsFile.close();

        // find current time
        time_t timeToday;
        time(&timeToday);
        tm* local_time = localtime(&timeToday);
        string timeNow = asctime(localtime(&timeToday));

        //storing habit x in daily_completed_habits.txt and timestamp
        if (habitFrequency == "d") {
            fstream completedHabitsFile;
            completedHabitsFile.open("daily_completed_habits.txt", ios ::app);
            if (completedHabitsFile.is_open()) {
                // find current month and day e.g (may-30)
                string month_data = split(timeNow,*" ",5,1) + "-" + split(timeNow,*" ",5,2);
                // marking the habit as complete in daily_completed_habits.txt file
                string lineEntry = habit + "@" + month_data;
                completedHabitsFile << lineEntry << endl;
            }
            completedHabitsFile.close();
        }

        //storing habit x in weekly_completed_habits.txt and timestamp
        else if (habitFrequency == "w") {
            fstream completedHabitsFile;
            completedHabitsFile.open("weekly_completed_habits.txt", ios ::app);
            if (completedHabitsFile.is_open()) {

                // finding the day of the year
                tm* local_time = localtime(&timeToday);
                int day_of_year = local_time->tm_yday;

                // Timestamp to be added to weekly_completed_habits.txt e.g '159-2026'
                string weekdayMonthDay = to_string(day_of_year) + "-" + split(timeNow,*" ",5,4);

                //marking the habit as complete
                string lineEntry = habit + "@" + weekdayMonthDay;
                completedHabitsFile << lineEntry << endl;
            }
            completedHabitsFile.close();
        }
        //storing habit x in monthly_completed_habits.txt and timestamp
        else {
            fstream completedHabitsFile;
            completedHabitsFile.open("monthly_completed_habits.txt", ios ::app);
            if (completedHabitsFile.is_open()) {
                int month = local_time->tm_mon;
                int year = local_time->tm_year + 1900;


                // Timestamp to be added to monthly_completed_habits.txt e.g '5-2026'
                string monthYear = to_string(month) + "-" + to_string(year);


                //marking the habit as complete
                string lineEntry = habit + "@" + monthYear;
                completedHabitsFile << lineEntry << endl;
            }
            completedHabitsFile.close();
        }

        cout << "Habit " << habit << " has been successfully marked!" << endl;
    }else {
        cout << "The habit you are trying to mark, does not exit!" << endl;
    }
    cout <<"-------------------------------------------------------------" << endl;
}

void delete_habit_completion_history(string habit_name, string habit_frequency) {

    // deleting habit if the frequency is daily from the daily_completed_habits.txt
    if (habit_frequency == "d") {
        fstream completedHabitsFile;
        fstream tempFiles;
        completedHabitsFile.open("daily_completed_habits.txt",ios ::in);
        tempFiles.open("temp_daily_completed_habits.txt", ios ::app);

        if (completedHabitsFile.is_open()) {
            string line;
            while (getline(completedHabitsFile,line)) {
                // store habit in tempFiles if it is not the same as habit_name
                if (split(line,*"@",2,0) != habit_name) {
                    tempFiles << line << endl;
                }
            }

        }

        // switch temp file with original daily completed files
        completedHabitsFile.close();
        tempFiles.close();
        remove("daily_completed_habits.txt");
        rename("temp_daily_completed_habits.txt" ,"daily_completed_habits.txt");
    }

    // deleting habit if the frequency is weekly from the weekly_completed_habits.txt
    else if (habit_frequency == "w") {

        fstream completedHabitsFile;
        fstream tempFiles;
        completedHabitsFile.open("weekly_completed_habits.txt",ios ::in);
        tempFiles.open("temp_weekly_completed_habits.txt", ios ::app);

        if (completedHabitsFile.is_open()) {
            string line;
            while (getline(completedHabitsFile,line)) {
                // store habit in tempFiles if it is not the same as habit_name
                if (split(line,*"@",2,0) != habit_name) {
                    tempFiles << line << endl;
                }
            }

        }

        // switch temp file with original weekly completed files
        completedHabitsFile.close();
        tempFiles.close();
        remove("weekly_completed_habits.txt");
        rename("temp_weekly_completed_habits.txt" ,"weekly_completed_habits.txt");
    }

    // deleting habit if the frequency is monthly from monthly_completed_habits.txt
    else if (habit_frequency == "m") {
        fstream completedHabitsFile;
        fstream tempFiles;
        completedHabitsFile.open("monthly_completed_habits.txt",ios ::in);
        tempFiles.open("temp_monthly_completed_habits.txt", ios ::app);

        if (completedHabitsFile.is_open()) {
            string line;
            while (getline(completedHabitsFile,line)) {
                // store habit in tempFiles if it is not the same as habit_name
                if (split(line,*"@",2,0) != habit_name) {
                    tempFiles << line << endl;
                }
            }

        }

        // switch temp file with original monthly completed files
        completedHabitsFile.close();
        tempFiles.close();
        remove("monthly_completed_habits.txt");
        rename("temp_monthly_completed_habits.txt" ,"monthly_completed_habits.txt");
    }
}

void delete_habit() {

    // habit to be deleted
    display_habits();
    cout <<"Please enter habit to delete: " << endl;
    string habit_name;
    cin >> habit_name;

    // change habit_name to lowercase
    transform(habit_name.begin(),habit_name.end(), habit_name.begin(), ::tolower);

    if (find_habit(habit_name)) {
        string habit_frequency;

        //deleting the habit in the habits.txt file
        fstream habitsFile;
        fstream tempFile;
        habitsFile.open("habits.txt", ios ::in);
        tempFile.open("temp_habits_file.txt", ios ::app);


        if (habitsFile.is_open()) {
            string line;
            while (getline(habitsFile,line)) {
                // store habit in tempFile if habit_name is not equal to habit
                if (split(line,*"@",3,0) != habit_name) {
                    tempFile << line << endl;
                }

                else {
                    // finding the frequency of the habit to be deleted
                    habit_frequency = split(line,*"@",3,2);
                }
            }
        }

        habitsFile.close();
        tempFile.close();
        remove("habits.txt");
        rename("temp_habits_file.txt","habits.txt");

        // deleting the habit in the habit completion marking files
        delete_habit_completion_history(habit_name,habit_frequency);

        // successful execution message
        cout <<"-------------------------------------------------------------" << endl;
        cout << "Habit " << habit_name << " successfully deleted." << endl;

    }else {
        // error message
        cout <<"-------------------------------------------------------------" << endl;
        cout << "Habit " << habit_name << " not found." << endl;
    }
    cout <<"-------------------------------------------------------------" << endl;
}

void update_habit() {
    //variable use
    string old_frequency, update_action, habit_name;
    cout <<"----------------------Updating Habit------------------------" << endl;

    // wait 1 second
    this_thread::sleep_for((chrono::seconds(1)));

    // entering updating information
    display_habits();
    cout <<"Enter name of habit to be updated:" <<endl;
    cin >>habit_name;

    cout <<"----------------------Available actions------------------------" << endl;
    cout <<"Frequency Update: F" <<endl <<"Habit Name update: N" <<endl << "Habit Description: D "<<endl;


    while (true) {

        // user input
        cout <<"-------------------------------------------------------------" << endl;
        cout << "Enter your chosen update :" <<endl;
        cin >> update_action;

        // change update_action to lower
        transform(update_action.begin(),update_action.end(),update_action.begin(),::tolower);

        // check if input is correct
        if (update_action == "f" || update_action == "n" || update_action == "d") {
            break;
        }
        else {
            cout <<"-------------------------------------------------------------" << endl;
            cout <<"Wrong input. Choose between F or N or D!" <<endl;
        }
    }
    cout <<"-------------------------------------------------------------" << endl;

    //updating the habit x features
    if (find_habit(habit_name)) {

        // updating habit frequency
        if (update_action == "f") {

            //inputting new frequency
            cout <<"Enter new frequency:" <<endl;
            string new_frequency;
            cin >>new_frequency;

            // updating habit frequency in habits.txt
            fstream habitFile;
            fstream tempFile;
            habitFile.open("habits.txt",ios ::in);
            tempFile.open("temp_habits.txt",ios ::app);

            if (habitFile.is_open()) {
                string line;
                while (getline(habitFile,line)) {
                    if (split(line,*"@",3,0) != habit_name) {
                        tempFile << line << endl;
                    }else {
                        // store new frequency
                        old_frequency = split(line,*"@",3,2);
                        string new_line = split(line,*"@",3,0) + "@" +
                            split(line,*"@",3,1) + "@" + new_frequency;
                        tempFile << new_line << endl;
                    }
                }
            }
            habitFile.close();
            tempFile.close();
            remove("habits.txt");
            rename("temp_habits.txt" ,"habits.txt");

            // deleting habit completion data in completion files
            delete_habit_completion_history(habit_name, old_frequency);
        }

        // updating habit x description
        else if (update_action == "d"){

            //new description from user
            cout<< "Enter the new description for habit "<< habit_name <<" : " <<endl;
            string new_description;
            cin >>new_description;

            //updating the description in habits.txt file
            fstream habitFile;
            fstream tempFile;
            habitFile.open("habits.txt",ios ::in);
            tempFile.open("temp_habits.txt",ios ::app);

            if (habitFile.is_open()) {
                string line;
                while (getline(habitFile,line)) {
                    if (split(line,*"@",3,0) != habit_name) {
                        tempFile << line << endl;
                    }

                    else {
                        // store new description
                        string new_line = split(line,*"@",3,0) +
                            "@" +new_description +"@" + split(line,*"@",3,2);
                        tempFile << new_line << endl;
                    }
                }
            }

            habitFile.close();
            tempFile.close();
            remove("habits.txt");
            rename("temp_habits.txt" ,"habits.txt");
        }
        //updating habit x name
        else {
            // user input
            cout <<"Enter new habit name:" <<endl;
            string new_name;
            cin >>new_name;

            //updating the habit name in the habits.txt
            fstream habitFile;
            fstream tempFile;
            habitFile.open("habits.txt",ios ::in);
            tempFile.open("temp_habits_file.txt",ios ::app);
            if (habitFile.is_open()) {
                string line;
                while (getline(habitFile,line)) {
                    if (split(line,*"@",3,0) != habit_name) {
                        tempFile << line << endl;
                    }else {
                        old_frequency = split(line,*"@",3,2);
                        string new_line = new_name + "@" + split(line,*"@",3,1) +"@"
                        + split(line,*"@",3,2);
                        tempFile << new_line << endl;
                    }
                }
            }
            habitFile.close();
            tempFile.close();
            remove("habits.txt");
            rename("temp_habits_file.txt" ,"habits.txt");

            //updating the habit name in the habit completion files
            fstream habitCompletionFile;
            fstream tempCompletionFile;
            if (old_frequency == "d"){
                //updating the habit name in daily_completed_habits.txt
                habitCompletionFile.open("daily_completed_habits.txt",ios ::in);
                tempCompletionFile.open("temp_daily_completed_habits.txt",ios ::app);
                if (habitCompletionFile.is_open()) {
                    string line;
                    while (getline(habitCompletionFile,line)) {
                        if (split(line,*"@",2,0) != habit_name) {
                            tempCompletionFile << line << endl;
                            cout << line << endl;
                        }else {
                            string new_line = new_name + "@" + split(line,*"@",2,1);
                            tempCompletionFile << new_line << endl;
                        }

                    }
                }
                habitCompletionFile.close();
                tempCompletionFile.close();
                remove("daily_completed_habits.txt");
                rename("temp_daily_completed_habits.txt" ,"daily_completed_habits.txt");
            }
            else if (old_frequency == "w") {
                //updating the habit name in weekly_completed_habits.txt
                habitCompletionFile.open("weekly_completed_habits.txt",ios ::in);
                tempCompletionFile.open("temp_weekly_completed_habits.txt",ios ::app);
                if (habitCompletionFile.is_open()) {
                    string line;
                    while (getline(habitCompletionFile,line)) {
                        if (split(line,*"@",2,0) != habit_name) {
                            tempCompletionFile << line << endl;
                        }else {
                            string new_line = new_name + "@" + split(line,*"@",2,1);
                            tempCompletionFile << new_line << endl;
                        }
                    }
                }
                habitCompletionFile.close();
                tempCompletionFile.close();
                remove("weekly_completed_habits.txt");
                rename("temp_weekly_completed_habits.txt" ,"weekly_completed_habits.txt");
            }
            else {
                //updating the habit name in monthly_completed_habits.txt
                habitCompletionFile.open("monthly_completed_habits.txt",ios ::in);
                tempCompletionFile.open("temp_monthly_completed_habits.txt",ios ::app);
                if (habitCompletionFile.is_open()) {
                    string line;
                    while (getline(habitCompletionFile,line)) {
                        if (split(line,*"@",2,0) != habit_name) {
                            tempCompletionFile << line << endl;
                        }else {
                            string new_line = new_name + "@" + split(line,*"@",2,1);
                            tempCompletionFile << new_line << endl;
                        }
                    }
                }
                habitCompletionFile.close();
                tempCompletionFile.close();
                remove("monthly_completed_habits.txt");
                rename("temp_monthly_completed_habits.txt" ,"monthly_completed_habits.txt");
            }

        }

        cout << "Habit successfully updated!" <<endl;
    }
    else {
        cout << "Habit " << habit_name << " not found." << endl;
    }
    cout <<"-------------------------------------------------------------" << endl;
}

string activities() {
    cout <<"Below are a list of activities you can do with your app." << endl
    <<"Please enter the corresponding letter to your action." << endl
    <<"-------------------------------------------------------------" << endl;
    //wait 2 seconds
    this_thread::sleep_for((chrono::seconds(2)));

    cout <<"Create : C" << endl <<"Mark A habit as complete: M" << endl << "Incomplete Habits Display: O" <<endl <<"Update habit: U"<<endl
    <<"Delete habit: D" << endl <<"Terminate program: T" << endl;

    cout <<"-------------------------------------------------------------" << endl;

    // storing user activity
    cout <<"Enter letter corresponding to your action:" <<endl;
    string activity;
    cin >>activity;

    // activity to lowercase
    transform(activity.begin(),activity.end(), activity.begin(), ::tolower);

    // check if correct activity letter has been entered
    if (activity != "c" && activity != "m" && activity != "u" && activity != "d" && activity != "t" && activity != "o") {
        cout <<"wrong letter was entered!" <<endl;
        activities();
    }

    return activity;
}

void display_strike() {
    display_habits();
    
}


void display_habits_to_complete() {
    vector <string> habits_to_complete;
    cout << "------------------------Checking Pending Habits (M|W|D)--------------------------" << endl;
    string frequency;
    while (true) {
        cout <<"Enter the type habit you want to check: " << endl <<"Monthly: M" << endl << "Weekly: W" << endl << "Daily: D"<< endl;
        cin >> frequency;
        transform(frequency.begin(),frequency.end(), frequency.begin(), ::tolower);
        if (frequency!= "m" && frequency != "w" && frequency != "d") {
            this_thread::sleep_for((chrono::seconds(1)));
            cout <<"------------------------------------------------------------------" << endl;
            cout <<"wrong letter was entered! Please enter between (M | W | D)!" <<endl;
            cout <<"------------------------------------------------------------------" << endl;
        }
        else {
            break;
        }
    }

    // current time
    time_t timeToday = time(0);

    if (frequency == "m") {
        fstream habits_file;
        fstream completed_habits_file;

        // storing all habit with the monthly frequency
        habits_file.open("habits.txt",ios ::in);
        vector<string> habits;
        if (habits_file.is_open()) {
            string line;
            while (getline(habits_file,line)) {
                if (split(line,*"@",3,2) == "m") {
                    string  habit_name = split(line,*"@",3,0);
                    habits.push_back(habit_name);
                    cout << habit_name << endl;
                }
            }
            habits_file.close();
            cout << "---------------Habits to be completed this month---------------------" << endl;
        }

        // finding the current time in month and year format

        tm* local_time = localtime(&timeToday);
        int month = local_time->tm_mon;
        int year = local_time->tm_year + 1900;

        // checking if all habits in habits array have been completed this month
        for (int i =0 ; i < habits.size(); i++) {

            bool habit_completed = false;
            completed_habits_file.open("monthly_completed_habits.txt", ios::in);
            if (completed_habits_file.is_open()) {
                string line;
                while (getline(completed_habits_file,line)) {
                    if (split(line,*"@",2,0) == habits[i]) {
                        string time_of_execution = split(line,*"@",2,1);
                        if (time_of_execution == (to_string(month) + "-" + to_string(year))) {
                            habit_completed = true;
                        }
                    }
                }
            }
            completed_habits_file.close();
            if (!habit_completed) {
                cout << i+1 << ". " << habits[i] << endl;
            }
        }
        cout << "---------------------------------------------------------" << endl;
    }
    else if (frequency == "w") {
        fstream completed_habit_file;
        fstream habits_file;

        habits_file.open("habits.txt",ios ::in);
        // store all habits in 1-D array
        vector<string> habits;
        if (habits_file.is_open()) {
            string line;
            while (getline(habits_file,line)) {
                if (split(line,*"@",3,2) == "w") {
                    habits.push_back(split(line,*"@",3,0));
                }
            }
            habits_file.close();
        }


        // find current year day and year

        tm* local_time = localtime(&timeToday);
        int day_of_year = local_time->tm_yday;

        //finding the year
        int year = local_time->tm_year + 1900;

        for (int i = 0 ; i < habits.size() ; i++) {
            bool habit_completed = false;
            completed_habit_file.open("weekly_completed_habits.txt",ios ::in);
            if (completed_habit_file.is_open()) {
                string line;
                while (getline(completed_habit_file,line)) {
                    if (split(line,*"@",2,0) == habits[i]) {
                        //returns time the habits was marked as complete
                        string time_of_execution = (split(line, *"@", 2, 1));

                        // split time in year and day of year
                        string day_of_execution = split(time_of_execution, *"-", 2, 0);
                        string year_of_execution = split(time_of_execution, *"-", 2, 1);

                        //check if habit was completed in the last 7 days

                        if ((stoi(day_of_execution) - day_of_year) < 8 && (stoi(year_of_execution) == (year))) {

                            habit_completed = true;
                            break;
                        }
                    }
                }
                completed_habit_file.close();

                //store habit if not completed
                if (!habit_completed) {
                    //habits_to_complete.push_back(habits[i]);
                    cout << habits[i] << endl;
                }
            }
        }
    }

    else {
        fstream habit_completed_habits;
        fstream habits_file;

        habits_file.open("habits.txt",ios ::in);
        // store all habits in 1-D array
        vector<string> habits;
        if (habits_file.is_open()) {
            string line;
            while (getline(habits_file,line)) {
                if (split(line,*"@",3,2) == "d") {
                    habits.push_back(split(line,*"@",3,0));
                }
            }
            habits_file.close();
        }

        // find current month and day
        time(&timeToday);
        string timeNow = asctime(localtime(&timeToday));
        string month_data = split(timeNow,*" ",5,1) + "-" + split(timeNow,*" ",5,2);

        // check if habit at specific index in habits has been completed for the day
        for (int i = 0 ; i < habits.size(); i++) {
            habit_completed_habits.open("daily_completed_habits.txt",ios ::in);
            if (habit_completed_habits.is_open()) {
                bool habit_completed = false; // remains false if the habit is not completed
                string line;
                // check if habit is marked as completed in daily_completed_habits.txt
                while (getline(habit_completed_habits,line)) {
                    if (split(line,*"@",2,0) == habits[i]) {
                        if (split(line,*"@",2,1) == month_data) {
                            habit_completed = true;
                            break;
                        }
                    }
                }
                // store habit if not found
                if (!habit_completed) {
                    habits_to_complete.push_back(habits[i]);
                }
            }
            habit_completed_habits.close();
        }
    }

}

int main() {
    cout << "----------------Welcome to the habit tracking app!----------------" << endl;
    this_thread::sleep_for((chrono::seconds(2)));


    while (true) {
        string activity = activities();
        // creating a habit
        if (activity == "c") {
            create_habit();
        }
        //making habit as complete
        else if (activity == "m") {
            mark_habit_as_complete();
        // updating habit info
        }else if (activity == "u") {
            update_habit();
        // delete habit
        }else if (activity == "d") {
            delete_habit();
        }
        // terminate program
        else if (activity == "t") {
            cout <<"Thank you for using the habit tracking app!" << endl;
            this_thread::sleep_for((chrono::seconds(2)));
            break;
        }
        // incomplete habits display
        else if (activity == "o") {
            display_habits_to_complete();
        }

        cout <<"----------------------------------------------------------" << endl;
    }
    return 0;
}

