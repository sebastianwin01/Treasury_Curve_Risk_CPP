import csv
import urllib.request
import io
from pathlib import Path

series = {
    "2Y": "DGS2",
    "5Y": "DGS5",
    "10Y": "DGS10",
    "30Y": "DGS30"
}

results = []  # Store the downloaded yields

for maturity, fred_id in series.items():

    url = f"https://fred.stlouisfed.org/graph/fredgraph.csv?id={fred_id}"

    with urllib.request.urlopen(url) as response:
        data = response.read().decode("utf-8")

    rows = list(csv.DictReader(io.StringIO(data)))

    valid_rows = [
        row for row in rows
        if row[fred_id] not in ("", ".")
    ]

    latest = valid_rows[-1]

    # Convert maturity and yield into numeric values
    years = int(maturity.replace("Y", ""))
    ytm = float(latest[fred_id]) / 100

    # Store the result
    results.append([years, ytm])

    print(maturity, latest["observation_date"], latest[fred_id])

# Locate the project's data directory
data_dir = Path(__file__).resolve().parent.parent / "data"

# Create directory if it does not exist
data_dir.mkdir(exist_ok=True)

# Create and write the CSV file
with open(data_dir / "latest_curve.csv", "w", newline="") as file:

    writer = csv.writer(file)

    writer.writerow(["maturity", "ytm"])

    writer.writerows(results)

print("CSV successfully created.")