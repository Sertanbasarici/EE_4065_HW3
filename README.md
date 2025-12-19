# EE4065 – Homework 3

This project implements basic image processing algorithms on an STM32 microcontroller.

## Q1 – Grayscale Otsu Thresholding
An 8-bit grayscale image is received from the PC.  
Otsu’s method is used to compute a global threshold and the image is converted to a binary image (0 / 255).

## Q2 – Color Image Otsu Thresholding
The input image is RGB.  
The image is first converted to grayscale, then the same Otsu thresholding algorithm from Q1 is applied.  
The only difference from Q1 is the RGB → grayscale conversion step.

## Q3 – Binary Morphological Operations
Morphological operations are applied to the binary image:
- Dilation  
- Erosion  
- Opening  
- Closing  

A 3×3 square structuring element is used.