// 6.4.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

// Global constant for the number of judges
const int NUM_JUDGES = 5;

// Function Prototypes

/**
 * Enter a score from a judge and validates the input.
 * Preconditions:
    - The user will interactively provide a numerical score.
 * Postconditions:
    - Returns a validated double value between 0.0 and 10.0.
 */

double getScore();

/**
 * Compare two scores to determine if the first value is lower than or equal to the second value.
 * Preconditions:
    - val1 and val2 are valid scores within the range [0.0, 10.0].
 * Postconditions:
    - Returns true if val1 <= val2, otherwise returns false.
 */
bool isLower(double val1, double val2);

/**
 * Compare two scores to determine if the first value is higher than or equal to the second value.
 * Preconditions:
    - val1 and val2 are valid scores within the range [0.0, 10.0].
 * Postconditions:
    - Returns true if val1 >= val2, otherwise returns false.
 */
bool isHigher(double val1, double val2);

/**
 * Calculate the average of the middle scores by dropping the highest and lowest scores.
 * Preconditions:
    - totalSum is the sum of all 5 scores.
    - minScore is the minimum of the 5 scores.
    - maxScore is the maximum of the 5 scores.
    - The number of scores used for averaging is 3 (NUM_JUDGES - 2).
 * Postconditions:
    - Returns the calculated average of the remaining three scores.
 */
double calcAverage(double totalSum, double minScore, double maxScore);


// Main Function

int main() {
    double scoreTotal = 0.0;
    double minScore, maxScore, currentScore, finalAverage;

    cout << "Welcome to the Star Search Scoring Program" << endl;
    cout << fixed << setprecision(1);

    // Get the first score to initialize minScore and maxScore
    cout << "\nEnter score for Judge 1:" << endl;
    currentScore = getScore();
    scoreTotal += currentScore;
    minScore = currentScore;
    maxScore = currentScore;

    // Process remaining judges
    for (int i = 2; i <= NUM_JUDGES; ++i) {
        cout << "\nEnter score for Judge " << i << ":" << endl;
        currentScore = getScore();
        scoreTotal += currentScore;

        // Check if current score updates the minimum
        if (isLower(currentScore, minScore)) {
            minScore = currentScore;
        }

        // Check if current score updates the maximum
        if (isHigher(currentScore, maxScore)) {
            maxScore = currentScore;
        }
    }

    // Calculate the final average
    finalAverage = calcAverage(scoreTotal, minScore, maxScore);

    // Display the final results
    cout << "\n--- Score Summary ---" << endl;
    cout << "Total raw score (all 5): " << scoreTotal << endl;
    cout << "Lowest score dropped:    " << minScore << endl;
    cout << "Highest score dropped:   " << maxScore << endl;
    cout << "-----------------------" << endl;
    cout << "Performer's Final Score: " << finalAverage << endl;
    cout << "-----------------------" << endl;

    return 0;
}


// Function Definitions

double getScore() {
    double score;
    bool inputValid = false;

    while (!inputValid) {
        cout << "Enter a score (0.0 to 10.0): ";

        if (!(cin >> score)) 
        {
            cout << "Invalid input. Please enter a numerical value." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Validation
        if (score >= 0.0 && score <= 10.0) {
            inputValid = true;
        }
        else {
            cout << "Error: Score must be between 0.0 and 10.0." << endl;
        }
    }
    return score;
}

bool isLower(double val1, double val2) {
    return val1 <= val2;
}

bool isHigher(double val1, double val2) {
    return val1 >= val2;
}

double calcAverage(double totalSum, double minScore, double maxScore) {
    // The number of scores used is total judges minus the highest and lowest ones dropped
    const int scoresToAverage = NUM_JUDGES - 2;

    // Subtract the dropped scores from the total sum
    double middleSum = totalSum - minScore - maxScore;

    // Calculate the average of the remaining three scores
    return middleSum / scoresToAverage;
}