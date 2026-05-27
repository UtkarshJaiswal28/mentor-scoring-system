# Mentor Evaluation System
# Overview

This project implements a Mentor Evaluation System that evaluates mentor performance using data from mentorship interactions.
mentors.csv, students.csv, interactions.csv, ratings.csv files and computes a **Mentor Score** for each mentor.The score reflects how effectively a mentor is supporting their mentees. Mentors are then ranked from best to worst and the results are saved to a file "mentor_scores.csv".


- “To make the code easier to understand, I have added clear and descriptive comments throughout the code.”

# The evaluation focuses on four key factors:

Student progress
Mentor responsiveness
Mentor engagement
Student feedback

The program reads mentorship data  from, calculates scores for each mentor, ranks them, and saves the results to a CSV file.

# Input Files

The system reads the following CSV files.

mentors.csv
-Contains mentor information.

students.csv
-Contains student progress information.

interactions.csv
-Records mentor-student interactions.

ratings.csv
-Contains student feedback ratings.

## Scoring Model

Each mentor receives four component scores.

1. Progress Score (P)

Measures the average project completion ratio of the mentor's students.
Formula:

- P = average(completed_projects / total_projects)

2. Responsiveness Score (R)

Measures how quickly a mentor responds to students.
Formula:

- R = 1 / (1 + response_time / 12)

This formula gives high score to lower response time which exactly fits with the condition 
Mentor who response they must have to recive a good   Responsiveness Score (here t is in hrs)

3. Engagement Score (E)

Measures how actively the mentor interacts with students.

Raw engagement score is calculated as:

- RawE = (3 × meetings) + (2 × reviews) + (0.1 × messages)

The idea is that different types of mentor activities contribute differently to meaningful mentorship, so we assign different weights. 

 Meetings are given the highest weight and,

 Messages receive the smallest weight.

It is mainlt because Meetings involve direct discussion and guidance to mentees
Meetings usually take more time and effort from the mentor


The raw engagement scores are then normalized using Min-Max normalization so that values fall between 0 and 1.

4. Feedback Score (F)

Measures student satisfaction based on ratings.

Formula:

- F = average_rating / 5

If a mentor has no ratings, a neutral value of 0.5 is assigned.

## Final Mentor Score

The final score is a weighted combination of the four metrics.

Final Score = 0.35P + 0.20R + 0.30E + 0.15F

# Weight distribution:

Metric	Weight
Progress	0.35
Responsiveness	0.20
Engagement	0.30
Feedback	0.15
                             
- Progress(0.35) has the highest weight because student outcomes are considered the most important metric.
                                                            
- Responsiveness	(0.20) has second weight becsuse student needs quick help when stuck.
                                                         
- Engagement	(0.30)  it measures Frequent interactions between student and mentor it has given second weight because interactions required time and effort both .

- Feedback	(0.15) it has the lowest weight because some student can be biased or subjective or somtimes student doen't give rating to a mentor


# Inactivity Decay

Mentors who have no interactions during the evaluation period receive a penalty.

- Formula:
newScore = oldScore × (1 − 0.10)

This reduces the score by 10% to account for inactivity.

If a mentor becomes inactive, their performance score should gradually decrease to reflect the lack of recent contribution.
A 10% reduction ensures mentors remain motivated to stay active.


# Bonus Feature 1
 — Fair Progress Calculation

Some students may not appear in interactions.csv if they never interacted with their mentor. If progress is calculated only from this file, those inactive students are ignored, which can artificially increase a mentor’s progress score.

To solve this, progress is calculated using all students listed in students.csv.

 Step 1 — Create Project → Mentor Mapping

While reading mentors.csv, the Projects column (e.g., `P1,P2`) is split and stored as a mapping:


```

P1 → M001
P2 → M001
P3 → M002

```

This allows the system to identify the mentor responsible for each project.

 Step 2 — Read Students

From students.csv, each student’s projectID, completed, and total tasks are stored.

 — Calculate Progress

The system loops through every student, finds their mentor using the project mapping, and computes:

```
student_progress = completed / total
```

Example:

```
S1 (P1) → M001 → 4/5 = 0.80
S2 (P1) → M001 → 3/5 = 0.60
S3 (P2) → M001 → 5/5 = 1.00
S4 (P2) → M001 → 0/5 = 0.00
S5 (P2) → M001 → 0/5 = 0.00
```

Final mentor progress:

```
P = (0.80 + 0.60 + 1.00 + 0.00 + 0.00) / 5 = 0.48

```

- Result

* Inactive students contribute **0 progress**
* All assigned students are counted
* The progress score **always remains between 0 and 1**
* Mentors with multiple projects are evaluated **fairly**

This method prevents inflated scores that occur when only active interactions are considered.


# Output
Console Output

The program prints a ranked mentor table:

Rank | MentorID | Name | P | R | E | F | Score
mentor_scores.csv

The program generates a CSV file containing the final mentor ranks.

To make mentor_scores.csv
- Compile the Code

Type this command:

g++ main.cpp -o program

- Run the Code

Now run it:

./program

# Libaries used--

The program uses the following C++ standard libraries:

- iostream

- fstream

- sstream

- vector

- map 

- algorithm

- iomanip

- cmath
