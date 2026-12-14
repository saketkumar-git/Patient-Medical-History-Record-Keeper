# Patient Medical History Record Keeper

A beginner-friendly C++ console project for maintaining clinic patient visit histories.

## Features
- Register patients with a unique numeric ID.
- Add consultation visits.
- Save each visit in append mode.
- Reload and display complete visit history.
- Calculate the most frequent diagnosis and total fees.
- Skip malformed history records with a warning.
- Validate calendar dates, including leap years, when entering and loading visits.
- Handle missing files on the first run.

## C++ concepts
Structures, arrays of structures, classes, objects, array of objects, file handling,
append mode, exception handling, loops, functions, and formatted console output.

## Files created when the program runs
- `patients.txt`: patient ID, name, and age.
- `patient_<ID>.txt`: visit history for an individual patient.

These files are created in the program's current working directory.

## Compile and run

### macOS / Linux (Terminal)
```bash
g++ -std=c++11 main.cpp -o patient_record
./patient_record
```

### Windows (MinGW)
```bash
g++ -std=c++11 main.cpp -o patient_record.exe
patient_record.exe
```

In VS Code, open the project folder, open Terminal, and run the commands above.

## Suggested demonstration
1. Register patient ID `101`, name `Amit Kumar`, age `22`.
2. Add a visit with diagnosis `FEVER01`, prescribed days `3`, fee `500`.
3. Add another visit for the same patient with diagnosis `FEVER01`, prescribed days `2`, fee `300`.
4. Add a third visit with diagnosis `COLD02`, prescribed days `4`, fee `400`.
5. View the history and summary.

Expected summary:
- Total visits: 3
- Most frequent diagnosis: FEVER01 (2 times)
- Total fee paid: Rs. 1200.00

## Notes
- This is an educational demonstration. Use fictional data only.
- It is not a clinical system and should not be used to store real patient information.
- The date validation checks real calendar dates, including leap years, but does not check whether a date is in the future.
- The program uses fixed-size arrays (100 patients and 100 visits loaded per patient) to keep the code suitable for a beginner college project.
