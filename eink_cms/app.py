\
import os
from datetime import datetime
from flask import Flask, request, render_template, redirect, url_for, flash, session, jsonify, abort
from flask_sqlalchemy import SQLAlchemy
from dotenv import load_dotenv

# Load .env if present
load_dotenv()

BASE_DIR = os.path.abspath(os.path.dirname(__file__))
DB_PATH = os.path.join(BASE_DIR, "cms.db")

app = Flask(__name__)
app.config["SECRET_KEY"] = os.getenv("FLASK_SECRET_KEY", "dev-secret-change-me")
app.config["SQLALCHEMY_DATABASE_URI"] = f"sqlite:///{DB_PATH}"
app.config["SQLALCHEMY_TRACK_MODIFICATIONS"] = False

db = SQLAlchemy(app)

CATEGORIES = ("joke", "riddle", "news")

class Content(db.Model):
    id = db.Column(db.Integer, primary_key=True)
    title = db.Column(db.String(200), nullable=False)
    body = db.Column(db.Text, nullable=False)
    category = db.Column(db.String(20), nullable=False)  # joke/riddle/news
    is_published = db.Column(db.Boolean, default=True)
    created_at = db.Column(db.DateTime, default=datetime.utcnow)
    updated_at = db.Column(db.DateTime, default=datetime.utcnow, onupdate=datetime.utcnow)

with app.app_context():
    db.create_all()

def require_login(view):
    from functools import wraps
    @wraps(view)
    def wrapped(*args, **kwargs):
        if not session.get("logged_in"):
            return redirect(url_for("login"))
        return view(*args, **kwargs)
    return wrapped

@app.route("/")
def index():
    if session.get("logged_in"):
        return redirect(url_for("dashboard"))
    return redirect(url_for("login"))

@app.route("/login", methods=["GET", "POST"])
def login():
    if request.method == "POST":
        username = request.form.get("username", "").strip()
        password = request.form.get("password", "")
        if username == os.getenv("ADMIN_USERNAME", "admin") and password == os.getenv("ADMIN_PASSWORD", "admin123"):
            session["logged_in"] = True
            flash("Welcome!")
            return redirect(url_for("dashboard"))
        flash("Invalid credentials")
    return render_template("login.html", title="Login")

@app.route("/logout")
def logout():
    session.clear()
    return redirect(url_for("login"))

@app.route("/dashboard")
@require_login
def dashboard():
    return render_template("dashboard.html", title="Dashboard")

@app.route("/content/new", methods=["GET", "POST"])
@require_login
def new_content():
    if request.method == "POST":
        title = request.form.get("title", "").strip()
        body = request.form.get("body", "").strip()
        category = request.form.get("category", "").strip().lower()
        is_pub = request.form.get("is_published", "yes") == "yes"

        if not title or not body or category not in CATEGORIES:
            flash("Please fill all fields correctly")
            return redirect(url_for("new_content"))

        item = Content(title=title, body=body, category=category, is_published=is_pub)
        db.session.add(item)
        db.session.commit()
        flash("Saved!")
        return redirect(url_for("list_content"))

    return render_template("new_content.html", title="New Content")

@app.route("/content", methods=["GET"])
@require_login
def list_content():
    items = Content.query.order_by(Content.created_at.desc()).all()
    return render_template("list_content.html", items=items, title="All Content")

@app.route("/content/<int:item_id>/delete", methods=["POST"])
@require_login
def delete_content(item_id):
    item = Content.query.get_or_404(item_id)
    db.session.delete(item)
    db.session.commit()
    flash("Deleted")
    return redirect(url_for("list_content"))

# -------- API (for ESP32) --------
def serialize_item(it: Content):
    return {
        "id": it.id,
        "category": it.category,
        "title": it.title,
        "body": it.body,
        "created_at": it.created_at.isoformat(timespec="seconds"),
    }

@app.route("/api/v1/latest")
def api_latest():
    cat = request.args.get("category", "").lower()
    if cat not in CATEGORIES:
        return jsonify({"error": "invalid category"}), 400
    item = Content.query.filter_by(category=cat, is_published=True).order_by(Content.created_at.desc()).first()
    if not item:
        return jsonify({"error": "no items"}), 404
    return jsonify(serialize_item(item))

@app.route("/api/v1/random")
def api_random():
    from sqlalchemy.sql import func
    cat = request.args.get("category", "").lower()
    if cat not in CATEGORIES:
        return jsonify({"error": "invalid category"}), 400
    item = Content.query.filter_by(category=cat, is_published=True).order_by(func.random()).first()
    if not item:
        return jsonify({"error": "no items"}), 404
    return jsonify(serialize_item(item))

if __name__ == "__main__":
    port = int(os.getenv("PORT", "5000"))
    app.run(host="0.0.0.0", port=port, debug=True)
