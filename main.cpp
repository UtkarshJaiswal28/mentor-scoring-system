#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;

struct Mentor{
    string id;
    string name;
    string domain;

    double  progress= 0;
    double responsiveness= 0;
     double  engagement=0;
     double feedback=0;
    double finalScore=0;

int menteeCount= 0;
};

struct Student{
    string id;
     string projectID;
    int completed;
     int total;
};

// split function to break a string into multiple smaller parts
vector<string> split(string line,char delim){
    vector<string> tokens;
     string token;
  stringstream ss(line);

    while(getline(ss,token,delim))
        tokens.push_back(token);

 return tokens;
}

//trim function to reomve blank space 
string trim(string s)   {
    int start = 0;
    int end = s.length()-1;
    while(start<=end && isspace(s[start])) start++;
     while(end>=start && isspace(s[end])) end--;
    return s.substr(start,end-start+1);
}

double responsivenessScore(double t)
{
    return 1.0/(1.0+t/12);
}

vector<string> splitCSVLine(string line)
{
    vector<string> tokens;
    string token;
    bool inQuotes = false;

    for (int i = 0; i < line.size(); i++)
    {
        char c = line[i];
        if (c == '"')
            inQuotes = !inQuotes;
        else if (c == ',' && !inQuotes)
        {
            tokens.push_back(trim(token));
            token.clear();
        }
        else
            token += c;
    }
    tokens.push_back(trim(token));
    return tokens;
}

// normalization
vector<double> normalise(vector<double> values){
    double minVal= *min_element(values.begin(), values.end());
    double maxVal= *max_element(values.begin(), values.end());
    double range= maxVal - minVal;
  vector<double> result;

    for (double v : values){
        if (range > 0)
            result.push_back((v - minVal) / range);
        else
            result.push_back(0.5); 
  }
    return result;
}


int main (){
map<string, Mentor>  mentors;
    map<string, Student> students;

    map<string, double> totalMeet;
    map<string, double> totalReview;
    map<string, double> totalMsg;
    map<string, double> totalResp;
  map<string, double> totalRating;
    map<string, int>    ratingCount;

      map<string, string> projectToMentor;

    string line;
 
    // reads mentors.csv
    ifstream mentorFile("mentors.csv");


    getline(mentorFile, line); 

    while (getline(mentorFile, line))  {
        if (line.empty()) continue;

        vector<string> row = split(line, ',');
        if (row.size() < 3) continue;

        Mentor m;
        m.id     = trim(row[0]);
        m.name   = trim(row[1]);
        m.domain = trim(row[2]);

if (row.size() >= 4){
            string mentorID = m.id;
            vector<string> projects = split(trim(row[3]), ',');

            for (int i = 0; i < projects.size(); i++){
                string proj = trim(projects[i]);
                if (!proj.empty())
                    projectToMentor[proj] = m.id;
            }
        }

        mentors[m.id] = m;
    }

    mentorFile.close(); 

    // reads students.csv
 ifstream studentFile("students.csv");

    getline(studentFile, line); 

    while (getline(studentFile, line))
    {
        if (line.empty()) continue;

        vector<string> row = split(line, ',');
        if (row.size() < 5) continue;

       Student s;
        s.id        = trim(row[0]);
        s.projectID = trim(row[2]); 
        s.completed = stoi(trim(row[3]));
        s.total     = stoi(trim(row[4]));

        students[s.id] = s;
     }

    studentFile.close();


       map<string, double> mentorProgressSum;
    map<string, int>    mentorStudentCount;
 for (auto& pair : students){
        Student& s = pair.second;
        if (!projectToMentor.count(s.projectID)) continue;
        string mentorID = projectToMentor[s.projectID];
        if (s.total > 0)
            mentorProgressSum[mentorID] += (double)s.completed / s.total;
        else
            mentorProgressSum[mentorID] += 0;

        mentorStudentCount[mentorID]++;
    }



// reads interactions.csv
    ifstream interactionFile("interactions.csv");

getline(interactionFile, line); 

    while (getline(interactionFile, line))  {
        if (line.empty()) continue;

        vector<string> row = split(line, ',');
        if (row.size() < 6) continue;

        string mentorID  = trim(row[0]);
        string studentID = trim(row[1]);
        int    meetings  = stoi(trim(row[2]));
        int    reviews   = stoi(trim(row[3]));
        int    messages  = stoi(trim(row[4]));
        double respTime  = stod(trim(row[5]));

        mentors[mentorID].menteeCount++;

        totalMeet[mentorID]   += meetings;
        totalReview[mentorID] += reviews;
        totalMsg[mentorID]    += messages;
        totalResp[mentorID]   += respTime;

    }

    interactionFile.close();


// reads feedbacks.csv
 ifstream ratingFile("feedbacks.csv");
  
    getline(ratingFile, line); 

    while (getline(ratingFile, line))
    {
        if (line.empty()) continue;

        vector<string> row = split(line, ',');
        if (row.size() < 3) continue;

        string mentorID = trim(row[0]);
        double rating   = stod(trim(row[2]));

        totalRating[mentorID] += rating;
        ratingCount[mentorID]++;
    }

    ratingFile.close();
\

//starting computing scores
    vector<string> mentorIDList;
    vector<double> rawEngagementList;

    for (auto& pair : mentors)
    {
        string  mentorID = pair.first;
        Mentor& m        = pair.second;

        int n = m.menteeCount;

         if (mentorStudentCount[mentorID] == 0 && n == 0) continue;

     // Progress Score (P) 
        if (mentorStudentCount[mentorID] > 0)
            m.progress = mentorProgressSum[mentorID] / mentorStudentCount[mentorID];
        else
            m.progress = 0;

        // Responsiveness Score (R) 
        if (n > 0)
        {
            double avgResp   = totalResp[mentorID] / n;
            m.responsiveness = responsivenessScore(avgResp);
        }
        else
            m.responsiveness = 0;

        // ── Raw Engagement 
        double rawE = 0;
        if (n > 0)
        {
            double meet   = totalMeet[mentorID]   / n;
            double review = totalReview[mentorID] / n;
            double msg    = totalMsg[mentorID]    / n;
            rawE = (meet * 3) + (review * 2) + (msg * 0.1);
        }
        mentorIDList.push_back(mentorID);
        rawEngagementList.push_back(rawE);

        // ── Feedback Score (F) 
        if (ratingCount[mentorID] > 0){
            double avgRating = totalRating[mentorID] / ratingCount[mentorID];
            m.feedback = avgRating / 5.0;
        }
        else {
            m.feedback = 0.5; // neutral if no rating
        }
    }

    // Normalise 
    vector<double> normEngagement = normalise(rawEngagementList);

    for (int i = 0; i < mentorIDList.size(); i++)
        mentors[mentorIDList[i]].engagement = normEngagement[i];
     
 //  final score calculation

    double w1 = 0.35;
    double w2 = 0.20;
    double w3 = 0.30;
    double w4 = 0.15;

    for (auto& pair : mentors)
    {
        Mentor& m = pair.second;

        m.finalScore = w1 * m.progress
                     + w2 * m.responsiveness
                     + w3 * m.engagement
                     + w4 * m.feedback;
    }


    // inactivity decay 

    double decayRate = 0.10;

    for (auto& pair : mentors) {
        if (pair.second.menteeCount == 0)
            pair.second.finalScore *= (1 - decayRate);
    }


    vector<Mentor> ranked;

    for (auto& pair : mentors)
        ranked.push_back(pair.second);

    sort(ranked.begin(), ranked.end(),
    [](Mentor& a, Mentor& b)   {
        return a.finalScore > b.finalScore;
    });
          

    //  Print result

    cout << fixed << setprecision(4);
    cout << "\n========== MENTOR RANKINGS ==========\n";
    cout << left
         << setw(6)  << "Rank"
         << setw(12) << "MentorID"
         << setw(20) << "Name"
         << setw(8)  << "P"
         << setw(8)  << "R"
         << setw(8)  << "E"
         << setw(8)  << "F"
         << setw(10) << "Score"
         << "\n";
    cout << string(80, '-') << "\n";

    for (int i = 0; i < ranked.size(); i++)
    {
        cout << left
             << setw(6)  << (i + 1)
             << setw(12) << ranked[i].id
             << setw(20) << ranked[i].name
             << setw(8)  << ranked[i].progress
             << setw(8)  << ranked[i].responsiveness
             << setw(8)  << ranked[i].engagement
             << setw(8)  << ranked[i].feedback
             << setw(10) << ranked[i].finalScore
             << "\n";
    }


    // result- mentor_scores.csv

    ofstream outFile("mentor_scores.csv");
    if (!outFile.is_open())
    {
        cout << "Error: could not write mentor_scores.csv" << endl;
        return 1;
    }

      

    outFile << "MentorID,Name,FinalMentorScore,Rank\n";

    for (int i = 0; i < ranked.size(); i++)
    {
        outFile << ranked[i].id        << ","
                << ranked[i].name      << ","
                << fixed << setprecision(6) << ranked[i].finalScore << ","
                << (i + 1)             << "\n";
    }

    outFile.close();

    cout << "\nResults saved to mentor_scores.csv\n";

    return 0;

}
