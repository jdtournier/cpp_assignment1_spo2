#!/usr/bin/python

import numpy as np
import random

def generate_ppg_data(filename, red_dc=500, red_ac=15, ir_dc=950, ir_ac=25, heart_rate_hz=1.2, duration_sec=2, fs=100):
    """
    Generates synthetic Red and IR PPG data.
    fs: Sampling frequency (Hz)
    """
    t = np.linspace(0, duration_sec, int(duration_sec * fs))
    heart_rate_hz = 1.2  # ~72 BPM

    # 1. Create the clean AC signal (sine wave + harmonics for a pulse shape)
    pulse = 0.5 * np.cos(2 * np.pi * heart_rate_hz * t) + \
            0.3 * np.cos(4 * np.pi * heart_rate_hz * t)

    # 2. Add DC Offsets and Scale AC components
    # Red light is absorbed more by deoxygenated blood
    red_ac *= pulse

    # IR light is absorbed more by oxygenated blood
    ir_ac *= pulse

    # 3. Add Gaussian Noise and a few "Motion Artifact" spikes
    red_signal = red_dc + red_ac + np.random.normal(0, 1.5, len(t))
    ir_signal = ir_dc + ir_ac + np.random.normal(0, 1.5, len(t))

    # Add a random spike (sensor glitch)
    spike_idx = random.randint(20, 80)
    red_signal[spike_idx] += random.uniform (10,20)
    ir_signal[spike_idx] += random.uniform (10,20)

    # 4. Format as C++ Header
    with open(filename, "w") as f:
        f.write("RED IR\n");
        for a,b in zip (red_signal, ir_signal):
          f.write(str(np.round(a,2)) + " " + str(np.round(b,2)) + "\n")

    print(f"File '{filename}' generated successfully with {len(t)} samples.")

if __name__ == "__main__":
    generate_ppg_data(filename="ppg1.txt", red_dc=600, red_ac=10, ir_dc=950, ir_ac=35, heart_rate_hz=1.2, duration_sec=2)
    generate_ppg_data(filename="ppg2.txt", red_dc=500, red_ac=15, ir_dc=900, ir_ac=42, heart_rate_hz=1.4, duration_sec=3)
    generate_ppg_data(filename="ppg3.txt", red_dc=520, red_ac=18, ir_dc=850, ir_ac=30, heart_rate_hz=1.5, duration_sec=2.5)

