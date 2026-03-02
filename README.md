[![Open in GitHub Codespaces](https://github.com/codespaces/badge.svg)](https://codespaces.new/jdtournier/cpp_assignment1_spo2/tree/solution?quickstart=1)


# BEng Biomedical Engineering
### Object-Oriented Programming (5CCYB041) &ndash; Assessment 1


## Objective

To demonstrate proficiency in C++ by developing a program to perform a defined computational task.


# Assessment criteria

Your submission will be marked according to the following criteria:

**40%: Performance**
- Does the program compile?
- Does the program run successfully?
- Is the output correct?
- Does the program meet all requirements?
- Is the code for each individual aspect of the task correct?
- Are command-line arguments handled correctly?

**30%: Design**
- Is the code logically organised?
- Does it use appropriate C++ features?
- Does it make good use of control and data structures?
- Does it make good use of functions?
- Does the code include error checking and appropriate handling?

**30%: Maintainability**
- Is the code easily understandable?
- Is the code designed for modularity and re-use?
- Is the code organised across multiple files?
- Are functions and variables given interpretable names?
- Does the code follow established naming conventions?
- Does the code include comments where appropriate?
- Is code indentation correct throughout?




---

# Introduction 

Pulse oximetry is a non-invasive method used in clinical settings to continuously monitor a patient’s blood oxygen saturation (SpO₂). The technique relies on a photoplethysmogram (PPG), an optically obtained signal that detects volumetric changes in blood within peripheral tissue (typically the fingertip or earlobe).

A pulse oximeter shines two wavelengths of light through the tissue: Red light (660 nm) and Infrared light (940 nm). These wavelengths are chosen because oxygenated and deoxygenated haemoglobin absorb them differently:
- Oxygenated haemoglobin (HbO₂) absorbs more Infrared light.
- Deoxygenated haemoglobin (Hb) absorbs more Red light.

The signal at each wavelength consists of a large constant DC component (tissue/bone absorption) and a small pulsing AC component (arterial blood flow). By comparing the ratio of these AC and DC components at both wavelengths, we can estimate the percentage of haemoglobin in the blood that is carrying oxygen.


# Instructions 

Your task in this assignment is to write a C++ program to read raw PPG sensor data from a file, process and analyse the signals, and write a diagnostic report to an output file.

Your program should perform the following main steps:
1. Load the raw PPG data from a text file specified as a command-line argument.
2. Apply a 3-point moving average filter to smooth both the Red and IR signals.
3. Extract features from the filtered signals: identify the Peak, Valley, AC component, and DC component for each wavelength.
4. Calculate the Ratio of Ratios (R) and convert it to an SpO₂ percentage.
5. Classify the patient’s oxygen saturation status based on clinical thresholds.
6. Write a summary report of the analysis to an output text file (specified as a command-line argument).

# Program requirements

## Command-line interface 

Your program should accept at least 2 arguments: the filename containing the raw PPG recording, and the filename to use for the output report.

## Loading the input data 

You are provided with three data files (`ppg1.txt`, `ppg2.txt` & `ppg3.txt`) containing synthetic PPG recordings. The data in each file is formatted as illustrated below:
```
RED        IR
1025.3     1550.8
1030.1     1548.2
1078.6     1502.4
1102.4     1479.1
...
```

In more detail:
- The first line consists of the labels for each signal channel. There will always be exactly two columns: RED and IR.
- Subsequent lines consist of the raw sensor readings, one Red value and one IR value per line, separated by whitespace.
- Your program should be capable of loading any file provided in this format, regardless of the number of data rows.

## Computing a moving average filter for noise reduction

Raw PPG signals contain high-frequency noise and sensor glitches. To smooth the data, apply a 3-point moving average filter to both the Red and IR signals.

For every element $i$ in your data (excluding the first and last elements), compute:

$$ d_\textrm{filtered} = \frac{d[i-1] + d[i] + d[i+1]}{3} $$

The first and last elements of the raw data are excluded from the filtered output. Therefore, if the raw signal has $N$ samples, the filtered signal will have $N−2$ samples.

## Feature Extraction

For both the Red and IR filtered signals, your program should identify the following:
- **Peak**: The maximum value in the filtered signal.
- **Valley**: The minimum value in the filtered signal.
- **AC**: The pulsatile magnitude, calculated as Peak − Valley.
- **DC**: The baseline absorption value, defined as the Valley.

## SpO₂ Calculation

Step 1: calculate the Ratio of Ratios ($\textrm{RR}$):

$$ \textrm{RR} = \frac{\textrm{AC}_\textrm{red} / \textrm{DC}_\textrm{red} }{\textrm{AC}_\textrm{IR} / \textrm{DC}_\textrm{IR}} $$

Where $`\textrm{AC}_\textrm{red}`$ and $`\textrm{DC}_\textrm{red}`$ are the AC and DC computed on the red signal, and $`\textrm{AC}_\textrm{IR}`$ and $`\textrm{DC}_\textrm{IR}`$ are the AC and DC computed on the infrared signal  

Step 2: convert $\textrm{RR}$ to an SpO₂ percentage using the linear approximation:

$$ \textrm{SpO₂}(\textrm{\\%}) = 110 - 25\times \textrm{RR} $$

## Classifying the Oxygen Saturation Status

Your program should use the computed SpO₂ value to classify the patient’s status as follows:

| SpO₂ Range | Classification | Interpretation | 
|---|---|:---|
| >=95% | Normal | Healthy oxygen level |
| 90% &ndash; 95% | Low | Below normal |
| <90% | Critical | Hypoxemia - requires urgent attention |
 

## Writing the result to file

Your program should write its final report to the text file specified as the second command-line argument. This should include:
- The name of the input PPG data file.
- The number of filtered samples.
- The Peak, Valley, AC, and DC values for both Red and IR filtered signals.
- The computed Ratio of Ratios (RR).
- The estimated SpO₂ percentage.
- The classification: ‘Normal’, ‘Low’, or ‘Critical’.

An example report is shown below:

```
PPG file: ppg1.txt
Samples available after filtering: 198
Red signal: Peak = 609.843 Valley = 594.717 AC = 15.1267 DC = 594.717
IR signal: Peak = 978.72 Valley = 934.243 AC = 44.4767 DC = 934.243
Ratio of Ratios (RR): 0.53427
Estimated SpO2: 96.6432%
Status: Normal
```
