# Ideation Document — Mentor Scoring System

1. Introduction

The objective of this system is to design a data-driven method to evaluate mentor performance using measurable indicators derived from mentorship datasets. Since mentorship quality depends on multiple factors such as student progress, mentor responsiveness, interaction frequency, and student feedback, the system combines these metrics into a single composite score.

I have tried to make the design of the code to be simple , using basics formulas to calculate mentors score and rank 


- “To make the code easier to understand, I have added clear and descriptive comments throughout the code.”

2. Responsiveness Function (R(t_{avg}))

Mentor responsiveness measures how quickly mentors reply to student queries. Faster responses improve student productivity and learning.

The responsiveness score is calculated using the function:

R(tavg) = 1 / (1 + tavg / 12)  (here t is in hrs)

Reason for choosing this function

This function has three desirable properties:

- Inverse relationship
As response time increases, responsiveness decreases.

- Smooth decay
The score decreases gradually rather than abruptly penalizing mentors.

3. Weight Selection (w₁, w₂, w₃, w₄)

The final mentor score is computed as:

Score = w₁P + w₂R + w₃E + w₄F

Where:

P = Progress
R = Responsiveness
E = Engagement
F = Feedback

- Progress(0.35) has the highest weight because student outcomes are considered the most important metric.

- Responsiveness	(0.20) has second weight becsuse student needs quick help when stuck.

- Engagement	(0.30)  it measures Frequent interactions between student and mentor it has given second weight because interactions required time and effort both .

- Feedback	(0.15) it has the lowest weight because some student can be biased or subjective or somtimes student doen't give rating to a mentor

4. Handling Feedback Bias

Student feedback can sometimes be unreliable due to:

personal bias
emotional reactions
unfair ratings

To reduce the impact of biased feedback, the following steps are used:

- Rating normalization

Ratings are converted to a 0–1 scale:

F = average_rating / 5

- Neutral value for missing feedback

If a mentor has no ratings, the system assigns a neutral score of 0.5 instead of 0.

This prevents mentors from being unfairly penalized due to lack of feedback.

5. Implementation of bonus 1 part 

### Bonus Feature 1 — Handling Multiple Project Participation

Some students may not appear in interactions.csv if they never interacted with their mentor. If progress is calculated only from this file, those inactive students are ignored, which can inflate a mentor’s progress score.
To ensure fairness, progress is computed using all students listed in students.csv.

Step 1 — Project → Mentor Mapping

While reading mentors.csv, the Projects column (e.g., P1,P2) is split and stored as a mapping so that each project can be linked to its mentor.

Example:

P1 → M001
P2 → M001
P3 → M002
Step 2 — Read Student Data

From students.csv, each student’s projectID, completed tasks, and total tasks are stored. Using the project mapping, the system identifies which mentor supervises that student.

Step 3 — Calculate Mentor Progress

For every student, progress is calculated as:

progress = completed / total

All student progress values belonging to a mentor are averaged:

P = (sum of student progress) / total students assigned

Inactive students automatically contribute 0 progress, ensuring that mentors are evaluated based on all their assigned students, not just those who interacted.


6. Assumptions Made

- Different interaction types require different effort levels, therefore engagement is calculated using weighted interactions:

RawE = (3 × meetings) + (2 × reviews) + (0.1 × messages)

 Meetings are given the highest weight and,

 Messages receive the smallest weight.

It is mainlt because Meetings involve direct discussion and guidance to mentees
Meetings usually take more time and effort from the mentor

- Engagement scores are normalized using Min–Max normalization