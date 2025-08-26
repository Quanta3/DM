import pandas as pd

# Example sales dataset
data = {
    "Product": ["Laptop", "Laptop", "Mobile", "Mobile", "Tablet", "Tablet"],
    "Region": ["North", "South", "North", "South", "North", "South"],
    "Sales": [20, 15, 30, 25, 10, 5]
}

df = pd.DataFrame(data)

# Function to calculate T-weight and D-weight
def calculate_weights(df, product, region):
    # Total sales in the given region (class)
    total_region_sales = df[df["Region"] == region]["Sales"].sum()
    
    # Sales of the product in the given region
    product_region_sales = df[(df["Product"] == product) & (df["Region"] == region)]["Sales"].sum()
    
    # Total sales of that product across all regions
    total_product_sales = df[df["Product"] == product]["Sales"].sum()
    
    # T-weight: representativeness within the region
    t_weight = product_region_sales / total_region_sales if total_region_sales > 0 else 0
    
    # D-weight: distinctiveness of the product for that region
    d_weight = product_region_sales / total_product_sales if total_product_sales > 0 else 0
    
    return round(t_weight, 3), round(d_weight, 3)


# Example: T-weight and D-weight for Mobile in North
t, d = calculate_weights(df, "Mobile", "North")
print("T-weight (Mobile, North):", t)
print("D-weight (Mobile, North):", d)

# Example: T-weight and D-weight for Laptop in South
t, d = calculate_weights(df, "Laptop", "South")
print("T-weight (Laptop, South):", t)
print("D-weight (Laptop, South):", d)
