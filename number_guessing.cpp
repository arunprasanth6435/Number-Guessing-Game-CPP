
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

int main() {

    // Random number generator
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> distribution(1, 100);

    int bestScore = numeric_limits<int>::max();
    string playAgain;

    cout << "===== NUMBER GUESSING GAME =====\n";

    do {
        int secretNumber = distribution(gen);
        int guess;
        int attempts = 0;
        string input;

        cout << "\nGuess the number between 1 and 100!\n";

        while (true) {

            cout << "\nEnter your guess: ";

            if (!getline(cin, input)) {
                cout << "\nInput ended. Goodbye!\n";
                return 0;
            }

            // Validate numeric input
            istringstream iss(input);

            if (!(iss >> guess)) {
                cout << "Invalid input! Please enter a number.\n";
                continue;
            }

            // Reject extra characters
            iss >> ws;

            if (!iss.eof()) {
                cout << "Invalid input! Enter only a number.\n";
                continue;
            }

            // Validate range
            if (guess < 1 || guess > 100) {
                cout << "Enter a number between 1 and 100.\n";
                continue;
            }

            // Count only valid guesses
            attempts++;

            if (guess > secretNumber) {
                cout << "Too High! Try again.\n";
            }
            else if (guess < secretNumber) {
                cout << "Too Low! Try again.\n";
            }
            else {
                cout << "\nCongratulations! You guessed it!\n";
                cout << "Total attempts: " << attempts << endl;

                if (attempts < bestScore) {
                    bestScore = attempts;
                    cout << "New Best Score: "
                         << bestScore << " attempts!\n";
                }
                else {
                    cout << "Best Score: "
                         << bestScore << " attempts.\n";
                }

                break;
            }
        }

        // Ask to play again
        while (true) {
            cout << "\nPlay again? (y/n): ";

            if (!getline(cin, playAgain)) {
                cout << "\nGoodbye!\n";
                return 0;
            }

            if (playAgain == "y" || playAgain == "Y" ||
                playAgain == "n" || playAgain == "N") {
                break;
            }

            cout << "Invalid choice! Enter y or n.\n";
        }

    } while (playAgain == "y" || playAgain == "Y");

    cout << "\nThanks for playing!\n";
    cout << "Final Best Score: ";

    if (bestScore == numeric_limits<int>::max()) {
        cout << "No completed games.\n";
    } else {
        cout << bestScore << " attempts.\n";
    }

    return 0;
}
