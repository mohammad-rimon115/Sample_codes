# Problem Set 01: Chest X-Ray Classification Using CNN

## Project Overview
This project uses a Convolutional Neural Network (CNN) to classify pediatric chest X-ray images into NORMAL and PNEUMONIA categories.

## Dataset
The dataset contains three folders:
- Train
- Test
- Validation

Each folder contains NORMAL and PNEUMONIA images.

## Technologies Used
- Python
- TensorFlow
- Keras
- NumPy
- Matplotlib
- Scikit-learn

## Data Preprocessing
- Image resizing to 180x180 pixels.
- Conversion to grayscale.
- Pixel normalization.
- Batch size of 32.

## Model Architecture
- Three Convolutional Layers
- Three Max Pooling Layers
- Flatten Layer
- Dense Layer
- Dropout Layer
- Sigmoid Output Layer

## Model Training
- Optimizer: Adam
- Loss Function: Binary Crossentropy
- Epochs: 10

## Results

Test Accuracy: 80%

| Metric | NORMAL | PNEUMONIA |
|---|---:|---:|
| Precision | 0.97 | 0.76 |
| Recall | 0.48 | 0.99 |
| F1-score | 0.64 | 0.86 |

## Conclusion
The CNN model performed better at identifying PNEUMONIA images than NORMAL images. Further improvements are required to improve the classification performance.

This project is for educational purposes only and is not intended for clinical diagnosis.
