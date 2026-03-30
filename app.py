import subprocess
from flask import Flask, render_template, jsonify

app = Flask(__name__)


@app.route("/")
def home():
    return render_template("index.html")
@app.route("/run")
def run():
    result = subprocess.run(
        ["./app"],
        cwd="../cpp",
        capture_output=True,
        text=True
    )

    bins = []
    route = []

    lines = result.stdout.splitlines()

    for line in lines:
        line = line.strip()

        if not line:
            continue

        # ROUTE
        if line.startswith("Route:"):
            route_str = line.replace("Route:", "").strip()
            route = [int(x) for x in route_str.split() if x.isdigit()]

        # BIN DATA
        else:
            parts = line.split()

            # ensure numeric bin line
            if len(parts) == 4 and all(p.replace("-", "").isdigit() for p in parts):
                bins.append({
                    "id": int(parts[0]),
                    "x": int(parts[1]),
                    "y": int(parts[2]),
                    "fill": int(parts[3])
                })

    return jsonify({"bins": bins, "route": route})

if __name__ == "__main__":
    app.run(debug=True)