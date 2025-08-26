import pandas as pd

# ---------------------------
# Step 1: Load Dataset
# ---------------------------
# Sample dataset (you can replace with sales.csv)
data = {
    "Date": ["2024-01-05", "2024-01-10", "2024-02-15", "2024-02-18",
             "2024-03-01", "2024-03-10", "2024-03-15"],
    "Product": ["Laptop", "Phone", "Laptop", "Tablet", "Phone", "Laptop", "Tablet"],
    "City": ["Mumbai", "Mumbai", "Pune", "Pune", "Nagpur", "Mumbai", "Pune"],
    "State": ["Maharashtra", "Maharashtra", "Maharashtra", "Maharashtra",
              "Maharashtra", "Maharashtra", "Maharashtra"],
    "Sales_Amount": [80000, 20000, 75000, 30000, 25000, 85000, 40000],
    "Quantity": [10, 30, 8, 15, 25, 12, 20]
}

df = pd.DataFrame(data)
df["Date"] = pd.to_datetime(df["Date"])
df["Month"] = df["Date"].dt.month
df["Year"] = df["Date"].dt.year

print("Original Dataset:\n", df, "\n")

# ---------------------------
# Step 2: Base Cube Creation
# ---------------------------
base_cube = df.groupby(["Product", "State"])["Sales_Amount"].sum().reset_index()
print("Base Cube (Sales per Product & State):\n", base_cube, "\n")

# ---------------------------
# Step 3: Slice Operation
# ---------------------------
slice_cube = df[df["Year"] == 2024]
print("Slice Operation (Year = 2024):\n", slice_cube, "\n")

# ---------------------------
# Step 4: Dice Operation
# ---------------------------
dice_cube = df[(df["Product"].isin(["Laptop", "Phone"])) &
               (df["City"].isin(["Mumbai", "Pune"]))]
print("Dice Operation (Laptop/Phone in Mumbai/Pune):\n", dice_cube, "\n")

# ---------------------------
# Step 5: Roll-Up (City → State)
# ---------------------------
rollup_cube = df.groupby("State")["Sales_Amount"].sum().reset_index()
print("Roll-Up Operation (City → State):\n", rollup_cube, "\n")

# ---------------------------
# Step 6: Drill-Down (Year → Month)
# ---------------------------
drilldown_cube = df.groupby(["Year", "Month"])["Sales_Amount"].sum().reset_index()
print("Drill-Down Operation (Year → Month):\n", drilldown_cube, "\n")

# ---------------------------
# Step 7: Pivot Operation
# ---------------------------
pivot_cube = pd.pivot_table(df, values="Sales_Amount", index="Product", columns="City", aggfunc="sum")
print("Pivot Operation (Product vs City):\n", pivot_cube, "\n")

print("Dice Cube : ")
print(dice_cube)
print()
print("Pivot")
print(pd.pivot_table(data = df, values = "Sales_Amount", index="Year", columns="City", aggfunc="median"))

