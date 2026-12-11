const SUBJECTS = ["Mathematics", "Physics", "Basic Electrical", "Electronics", "C Programming"];
const STORAGE_KEY = "studentPerformanceAnalyzerRecords";
const THEME_KEY = "studentPerformanceAnalyzerTheme";

const form = document.getElementById("studentForm");
const marksFields = document.getElementById("marksFields");
const message = document.getElementById("formMessage");
const searchInput = document.getElementById("searchInput");
const studentTable = document.getElementById("studentTable");
const themeToggle = document.getElementById("themeToggle");
const themeIcon = document.getElementById("themeIcon");
const themeLabel = document.getElementById("themeLabel");

let students = loadStudents();

function applyTheme(theme) {
  const isDark = theme === "dark";
  document.documentElement.setAttribute("data-theme", isDark ? "dark" : "light");
  if (themeIcon) themeIcon.textContent = isDark ? "☀" : "☾";
  if (themeLabel) themeLabel.textContent = isDark ? "Light" : "Dark";
}

function initTheme() {
  const savedTheme = localStorage.getItem(THEME_KEY) || "light";
  applyTheme(savedTheme);

  if (themeToggle) {
    themeToggle.addEventListener("click", () => {
      const current = document.documentElement.getAttribute("data-theme") === "dark" ? "dark" : "light";
      const next = current === "dark" ? "light" : "dark";
      localStorage.setItem(THEME_KEY, next);
      applyTheme(next);
    });
  }
}

function loadStudents() {
  try {
    const value = JSON.parse(localStorage.getItem(STORAGE_KEY) || "[]");
    return Array.isArray(value) ? value : [];
  } catch {
    return [];
  }
}

function saveStudents() {
  localStorage.setItem(STORAGE_KEY, JSON.stringify(students));
}

function escapeHTML(value) {
  return String(value).replace(/[&<>"']/g, ch => ({
    "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;"
  })[ch]);
}

function gradeFor(average) {
  if (average >= 90) return "A";
  if (average >= 75) return "B";
  if (average >= 60) return "C";
  if (average >= 40) return "D";
  return "F";
}

function createMarkInputs() {
  if (!marksFields) return;
  marksFields.innerHTML = SUBJECTS.map((subject, index) =>
    `<label>${subject}<input type="number" min="0" max="100" step="1" required id="mark${index}" placeholder="0–100"></label>`
  ).join("");
}

function renderStats() {
  const totalEl = document.getElementById("totalStudents");
  if (!totalEl) return;
  const count = students.length;
  const classAverage = count ? students.reduce((sum, s) => sum + s.average, 0) / count : 0;
  const topper = count ? students.reduce((best, s) => s.average > best.average ? s : best) : null;
  totalEl.textContent = count;
  document.getElementById("classAverage").textContent = `${classAverage.toFixed(2)}%`;
  document.getElementById("topPerformer").textContent = topper ? topper.name : "—";
  document.getElementById("topAverage").textContent = topper ? `${topper.average.toFixed(2)}% average` : "Add a student to begin";
  document.getElementById("needsAttention").textContent = students.filter(s => s.average < 60).length;
}

function renderTable() {
  if (!studentTable) return;
  const query = searchInput ? searchInput.value.trim().toLowerCase() : "";
  const filtered = students.filter(s => s.name.toLowerCase().includes(query) || s.id.toLowerCase().includes(query));
  if (!filtered.length) {
    studentTable.innerHTML = `<tr><td colspan="7" class="table-empty">${students.length ? "No matching student records." : "No student records yet. Add your first student."}</td></tr>`;
    return;
  }
  studentTable.innerHTML = filtered.map(s => {
    const attention = s.average < 60;
    return `<tr>
      <td><div class="student-name">${escapeHTML(s.name)}</div><div class="student-sub">Academic record</div></td>
      <td>${escapeHTML(s.id)}</td><td>${s.total} / 500</td><td><strong>${s.average.toFixed(2)}%</strong></td>
      <td><span class="grade">${s.grade}</span></td>
      <td><span class="status ${attention ? "attention" : ""}">${attention ? "Needs attention" : "On track"}</span></td>
      <td><button class="delete-button" data-delete="${escapeHTML(s.id)}" type="button">Delete</button></td>
    </tr>`;
  }).join("");
}

function renderSubjectAverages() {
  const container = document.getElementById("subjectAverages");
  if (!container) return;
  if (!students.length) {
    container.innerHTML = `<div class="empty-state">Add student records to see class insights.</div>`;
    return;
  }
  container.innerHTML = SUBJECTS.map((subject, index) => {
    const average = students.reduce((sum, s) => sum + s.marks[index], 0) / students.length;
    return `<div class="bar-item"><span>${subject}</span><div class="bar-track"><div class="bar-fill" style="width:${average}%"></div></div><span class="bar-value">${average.toFixed(1)}%</span></div>`;
  }).join("");
}

function render() {
  renderStats();
  renderTable();
  renderSubjectAverages();
}

function showMessage(text, isError) {
  if (!message) return;
  message.textContent = text;
  message.className = `form-message ${isError ? "error" : "success"}`;
}

if (form) {
  form.addEventListener("submit", event => {
    event.preventDefault();
    const id = document.getElementById("studentId").value.trim();
    const name = document.getElementById("studentName").value.trim();
    const marks = SUBJECTS.map((_, index) => Number(document.getElementById(`mark${index}`).value));
    if (!id || !name) return showMessage("Please enter both student ID and name.", true);
    if (students.some(s => s.id.toLowerCase() === id.toLowerCase())) return showMessage("That student ID already exists.", true);
    if (marks.some(mark => !Number.isInteger(mark) || mark < 0 || mark > 100)) return showMessage("Enter whole-number marks from 0 to 100 for every subject.", true);
    const total = marks.reduce((sum, mark) => sum + mark, 0);
    const average = total / SUBJECTS.length;
    students.push({ id, name, marks, total, average, grade: gradeFor(average) });
    saveStudents();
    form.reset();
    showMessage("Student record saved successfully.", false);
    render();
    document.getElementById("mark0")?.focus();
  });
}

if (searchInput) {
  searchInput.addEventListener("input", renderTable);
}

if (studentTable) {
  studentTable.addEventListener("click", event => {
    const button = event.target.closest("[data-delete]");
    if (!button) return;
    const id = button.dataset.delete;
    if (!confirm(`Delete the record for student ID ${id}?`)) return;
    students = students.filter(s => s.id !== id);
    saveStudents();
    render();
  });
}

initTheme();
createMarkInputs();
render();