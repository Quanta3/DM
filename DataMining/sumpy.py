import numpy as np
import matplotlib.pyplot as plt

# Example dataset
data = [5, 7, 8, 12, 13, 14, 18, 21, 23, 30]

# Five-number summary
minimum = np.min(data)
q1 = np.percentile(data, 25)
median = np.median(data)
q3 = np.percentile(data, 75)
maximum = np.max(data)

five_num_summary = {
    "Minimum": minimum,
    "Q1": q1,
    "Median": median,
    "Q3": q3,
    "Maximum": maximum
}

print(five_num_summary)

# Plotting box plot for the dataset
plt.boxplot(data, vert=True)
plt.title("Box Plot of Dataset")
plt.xlabel("Values")
plt.show()
