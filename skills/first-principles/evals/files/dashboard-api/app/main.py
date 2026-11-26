from fastapi import FastAPI, Depends
from sqlalchemy.orm import Session
from .db import get_session
from .models import Project

app = FastAPI()

@app.get("/projects/overview")
def projects_overview(db: Session = Depends(get_session)):
    result = []
    for p in db.query(Project).all():
        open_tasks = [t for t in p.tasks if t.status != "done"]
        result.append({
            "id": p.id,
            "name": p.name,
            "open_tasks": len(open_tasks),
            "total_tasks": len(p.tasks),
            "members": [m.name for m in p.members],
            "last_update": max((t.updated_at for t in p.tasks), default=None),
        })
    return result
