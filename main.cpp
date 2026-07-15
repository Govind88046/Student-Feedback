#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Feedback {
public:
    string studentName;
    string category;
    string comment;
    int rating;
    bool anonymous;
    string sentiment;

    void analyzeSentiment() {
        vector<string> positive = {
            "good", "excellent", "great", "amazing",
            "helpful", "best", "awesome"
        };

        vector<string> negative = {
            "bad", "poor", "worst", "boring",
            "slow", "terrible", "useless"
        };

        string temp = comment;
        transform(temp.begin(), temp.end(), temp.begin(), ::tolower);

        sentiment = "Neutral";

        for (string word : positive) {
            if (temp.find(word) != string::npos) {
                sentiment = "Positive 😊";
                return;
            }
        }

        for (string word : negative) {
            if (temp.find(word) != string::npos) {
                sentiment = "Negative 😞";
                return;
            }
        }
    }

    void inputFeedback() {
        cin.ignore();

        cout << "\nEnter Student Name: ";
        getline(cin, studentName);

        cout << "Submit anonymously? (1 = Yes, 0 = No): ";
        cin >> anonymous;
        cin.ignore();

        cout << "\nSelect Category:\n";
        cout << "1. Teaching Quality\n";
        cout << "2. Course Content\n";
        cout << "3. Lab Facilities\n";
        cout << "4. Placement Support\n";

        int choice;
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1: category = "Teaching Quality"; break;
            case 2: category = "Course Content"; break;
            case 3: category = "Lab Facilities"; break;
            case 4: category = "Placement Support"; break;
            default: category = "Other";
        }

        cout << "Rating (1-5): ";
        cin >> rating;
        cin.ignore();

        cout << "Enter Feedback Comment: ";
        getline(cin, comment);

        analyzeSentiment();
    }

    void display() {
        cout << "\n------------------------------\n";

        if (anonymous)
            cout << "Student: Anonymous\n";
        else
            cout << "Student: " << studentName << endl;

        cout << "Category : " << category << endl;
        cout << "Rating   : " << rating << "/5\n";
        cout << "Comment  : " << comment << endl;
        cout << "Sentiment: " << sentiment << endl;
    }
};

int main() {
    vector<Feedback> feedbacks;

    int n;
    cout << "How many feedback entries? ";
    cin >> n;

    double totalRating = 0;

    for(int i = 0; i < n; i++) {
        Feedback f;
        cout << "\n===== Feedback " << i + 1 << " =====\n";
        f.inputFeedback();

        totalRating += f.rating;
        feedbacks.push_back(f);
    }

    cout << "\n\n===== FEEDBACK REPORT =====\n";

    int positiveCount = 0;

    for(auto &f : feedbacks) {
        f.display();

        if(f.sentiment == "Positive 😊")
            positiveCount++;
    }

    cout << "\n===== ANALYTICS =====\n";

    cout << "Average Rating: "
         << totalRating / feedbacks.size()
         << "/5\n";

    double satisfaction =
        (totalRating / (feedbacks.size() * 5)) * 100;

    cout << "Overall Satisfaction: "
         << satisfaction << "%\n";

    cout << "Positive Feedback Count: "
         << positiveCount << endl;

    return 0;
}
