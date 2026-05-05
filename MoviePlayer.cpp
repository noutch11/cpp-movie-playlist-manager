/**
 * File: MoviePlayer.cpp
 * Author: Brian Noutchang
 * Desc: Definition of the MoviePlayer class. This will manage all our movies
*/

#include "MoviePlayer.h"

//Name: MoviePlayer - Default Constructor
//Precondition: None
//Postcondition: Creates a new MoviePlayer with m_filename of "proj5_movies.txt"
MoviePlayer::MoviePlayer() {
    m_filename = "proj5_movies.txt";
}
  
//Name: MoviePlayer - Overloaded Constructor
//Precondition: None
//Postcondition: Creates a new MoviePlayer with passed filename
MoviePlayer::MoviePlayer(string filename) {
    m_filename = filename;
}
  
//Name: ~MoviePlayer - Destructor
//Precondition: None
//Postcondition: Deallocates movies from m_movieCatalog
MoviePlayer::~MoviePlayer() {
    //deallocate each movies in movieCatalog starting from last element
    for (int i = (int)m_movieCatalog.size() - 1; i >= 0; i--) {
        Movie *currMovie = m_movieCatalog.at (i); //current movie in iteration
        delete currMovie;
        currMovie = nullptr;
    }

    m_movieCatalog.clear();
}
  
//Name: LoadCatalog()
//Precondition: Requires m_filename to be populated
//Postcondition: Dynamically allocates each movie and inserts into m_movieCatalog
//Hint:          Allowed to use stoi (string to integer) if needed
//Hint:          Allowed to use stoul (string to long) if needed
void MoviePlayer::LoadCatalog() {
    ifstream infile; //used to read from the file
    infile.open (m_filename);

    //while there is still content to be read
    while (infile.peek() > 0) {
        //vars to be read in
        string title, rating, genre, director, star, studio;
        int year, runtime;
	    long budget, gross;
        string yearStr, runtimeStr, budgetStr, grossStr; // to read the int/long values as strings

        if (infile.peek() == '\n')
            infile.ignore();

        /* data file in format: title;rating;genre;year;director;star;budget;gross;studio;runtime
            read 10 times per iteration, using ';' as delimiter
        */
       char delimeter = ';';
       getline (infile, title, delimeter);
       getline (infile, rating, delimeter);
       getline (infile, genre, delimeter);
       getline (infile, yearStr, delimeter);
       getline (infile, director, delimeter);
       getline (infile, star, delimeter);
       getline (infile, budgetStr, delimeter);
       getline (infile, grossStr, delimeter);
       getline (infile, studio, delimeter);
       getline (infile, runtimeStr);

       // convert from string to int/long
       year = stoi (yearStr);
       runtime = stoi (runtimeStr);
       budget = stol (budgetStr);
       gross = stol (grossStr);

       // create a new movie with following attributes and add to m_movieCatalog
       Movie *newMovie = new Movie (title, rating, genre, year, director, star, budget, gross, studio, runtime);
       m_movieCatalog.push_back(newMovie);

    }

    infile.close();
    cout << m_movieCatalog.size() << " movie files loaded.\n";
}
  
//Name: MainMenu
//Precondition: None
//Postcondition: Manages the menu
void MoviePlayer::MainMenu() {
    int choice; //menu choice entered by user
    //do while loop for input validation in main menu
    do {
        cout << "\nWhat would you like to do?\n";
        cout << "1. Display Movie by Type and Year\n";
        cout << "2. Add Movie to Playlist\n";
        cout << "3. Display Playlist\n";
        cout << "4. Sort Playlist by Year\n";
        cout << "5. Quit\n";
        cin >> choice;

        switch (choice) {
            case 1: DisplayMovie();
            break;
            case 2: AddMovie();
            break;
            case 3: DisplayPlaylist();
            break;
            case 4: SortPlaylist();
            break;
            case 5: // exit case
            cout << "Thank you for using the UMBC Movie Player!\n";
            return;
            break;
            default: cout << "Invalid entry";
        }
    }
    while (choice != 5);
}
  
//Name: DisplayMovie
//Desc: Asks user for year (between min and max year)
//      Asks user for genre (no validation)
//      Displays all movies with year and genre with location in vector
//      Uses iterators
//Precondition: m_movieCatalog, MIN_YEAR, and MAX_YEAR are all populated
//Postcondition: Returns count of movies found matching year and genre else 0
//Hint: Allowed to use ** if necessary
int MoviePlayer::DisplayMovie() {
    int year; // the year the user will enter
    string genre; // the genre the user will enter

    // do while for year validation
    do {
        cout << "Which year would you like to display? (" << MIN_YEAR << "-" << MAX_YEAR << ")\n";
        cin >> year;
    } while (year < MIN_YEAR || year > MAX_YEAR);
    cout << "*****" << year << "*****\n";

    if (cin.peek() == '\n')
        cin.ignore();
    cout << "Which genre would you like?\n";
    getline (cin, genre);
    cout << "*****" << genre << "*****\n";

    cout << "MOVIES TOTAL: " << m_movieCatalog.size() << endl;

    /** iterate through the vector and display movies with corresponding year and genre
    **/
    vector<Movie*>::const_iterator it; // create const iterator, as we just want to display vector contents and not edit
    int index = 1; // will be used to display the catalog number of the movies
    int count = 0; // will be used display number of movies found
    for (it = m_movieCatalog.begin(); it != m_movieCatalog.end(); it++) {
        Movie *currMovie = *it; // current movie in iteration

        // check if the year and genre matches
        if (currMovie->GetYear() == year) {
            // case insensitive approach to find a match for genre
            if (currMovie->GetGenre().length() == genre.length()) {
                bool flag = false;
                for (int i = 0; i < (int)genre.length(); i++) {
                    if (tolower(currMovie->GetGenre().at(i)) != tolower (genre.at(i)))
                        flag = true;
                }
                // flag will be true if genre's don't match
                if (!flag) {
                    cout << index << " " << *currMovie << endl;
                    count++;
                }
            }
        }

        index++;        
    }
    cout << count << " movies found.\n";
    return count;
}
  
//Name: AddMovie
//Desc: Calls DisplayMovie where user chooses year and genre
//      User enters index of movie to choose
//      Validates for number to be between 0 - m_movieCatalog size
//      Does NOT validate that movie chosen was from year and genre
//      Uses overloaded << operator to display the example below
//Example: Airplane! by Jim Abrahams from 1980 added to the playlist
//Precondition: m_movieCatalog is populated
//Postcondition: Adds pointer from m_catalog and inserts into m_playList
void MoviePlayer::AddMovie() {
    DisplayPlaylist();
    cout << "Choose the movie you would like to add to the playlist.\n";
    int choice; // user input
    
    // return if no matching movies found as there will be no displayed list to choose from
    if (DisplayMovie() == 0)
        return;

    // input validation
    do {
        cout << "Enter the number of the movie you would like to add: ";
        cin >> choice;
    } while (choice < 1 || choice > (int)m_movieCatalog.size());

    // add chosen movie to playlist
    Movie *chosenMovie = m_movieCatalog.at(choice-1);
    m_playList.PushBack (chosenMovie);
    cout << *chosenMovie << " added to the playlist.\n";
}
  
//Name: DisplayPlaylist
//Precondition: None (will indicate if list is empty)
//Postcondition: Displays the playlist using the overloaded << operator
void MoviePlayer::DisplayPlaylist() {
    if (m_playList.IsEmpty())
        cout << "The playlist is currently empty.\n";
    else {
        for (int i = 0; i < m_playList.GetSize(); i++) {
            Movie *currMovie = m_playList.At(i); // current movie in iteration
            cout << i+1 << ". " << *currMovie << endl;
        }
    }
}

//Name: SortPlaylist
//Precondition: None (will indicate if list is empty)
//Postcondition: Sorts the playlist by year
void MoviePlayer::SortPlaylist() {
      if (m_playList.GetSize() < 2) {
        cout << "A minimum of two movies is needed to sort.\n";
        return;
      }
    
    m_playList.Sort();
    cout << "Done sorting by year\n";
    cout << m_playList.GetSize() << " items sorted.\n";
}
  
//Name: StartPlayer
//Precondition: None (file name has already been provided)
//Postcondition: Loads file and calls main menu
void MoviePlayer::StartPlayer() {
    LoadCatalog();
    MainMenu();
}