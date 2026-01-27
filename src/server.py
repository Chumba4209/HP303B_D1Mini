from flask import Flask, request, jsonify
from pymongo import MongoClient
import datetime

app = Flask(__name__)

# MongoDB connection
client = MongoClient("localhost", 27017)
db = client["D1_Mini"]
collection_sgp30 = db["hp303b"]

print("MongoDB connected:", client, db, collection_sgp30)


# POST: Receive HP303B data
@app.route("/api/hp303b", methods=["POST"])
def write_hp303b_data():
    try:
        data = request.get_json()
        print("Received data:", data)

        # Add timestamp
        data["timestamp"] = datetime.datetime.now().isoformat()

        result = collection_sgp30.insert_one(data)

        return jsonify({
            "message": "HP303B data stored successfully",
            "id": str(result.inserted_id)
        }), 201

    except Exception as e:
        return jsonify({"error": str(e)}), 500


# GET: Fetch HP303B data

@app.route("/api/hp303b", methods=["GET"])
def get_sgp30_data():
    try:
        data = list(collection_hp303b.find({}, {"_id": 0}))
        return jsonify(data), 200
    except Exception as e:
        return jsonify({"error": str(e)}), 500


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
