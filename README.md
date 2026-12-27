# UPI Fraud Risk Detector

A rule-based UPI transaction risk detection system built in C++ as part of my journey of learning programming and exploring the intersection of finance and technology.

## Features

- UPI transaction risk analysis
- Risk score from 0 to 100
- Low, Medium and High risk classification
- Detection based on:
  - Transaction amount
  - New receiver
  - Previously reported receiver
  - Unusual transaction time
  - Multiple transactions
  - Incorrect PIN attempts
- Receiver UPI ID tracking
- Transaction history
- Fraud statistics
- File handling for persistent transaction records
- Input validation

## How It Works

The program assigns risk points to different suspicious transaction patterns.

For example:

- High transaction amount increases the risk score
- Transactions to new receivers increase risk
- Previously reported receivers receive additional risk points
- Transactions during unusual hours are flagged
- Multiple incorrect PIN attempts increase risk

The final score is classified as:

- **Low Risk:** Below 30
- **Medium Risk:** 30–59
- **High Risk:** 60–100

## Technologies Used

- C++
- STL Vector
- Structures
- File Handling
- Conditional Logic
- Loops

## Purpose

I built this project to strengthen my C++ fundamentals while applying programming concepts to a finance-related use case.

## Disclaimer

This is an educational, rule-based risk assessment project and is not intended to detect or prevent real-world banking fraud.
