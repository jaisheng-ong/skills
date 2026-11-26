from sqlalchemy import Column, Integer, String, ForeignKey, DateTime
from sqlalchemy.orm import declarative_base, relationship

Base = declarative_base()

class Project(Base):
    __tablename__ = "projects"
    id = Column(Integer, primary_key=True)
    name = Column(String, nullable=False)
    tasks = relationship("Task", back_populates="project")      # lazy="select" (default)
    members = relationship("Member", back_populates="project")  # lazy="select" (default)

class Task(Base):
    __tablename__ = "tasks"
    id = Column(Integer, primary_key=True)
    project_id = Column(Integer, ForeignKey("projects.id"))     # no index
    status = Column(String)
    updated_at = Column(DateTime)
    project = relationship("Project", back_populates="tasks")

class Member(Base):
    __tablename__ = "members"
    id = Column(Integer, primary_key=True)
    project_id = Column(Integer, ForeignKey("projects.id"))
    name = Column(String)
    project = relationship("Project", back_populates="members")
