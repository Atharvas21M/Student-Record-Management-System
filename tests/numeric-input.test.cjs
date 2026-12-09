// Run with node --test tests/numeric-input.test.cjs from the repository root.
const { test, before, beforeEach } = require("node:test");
const assert = require("node:assert/strict");
const { readFileSync } = require("node:fs");
const vm = require("node:vm");

// Use the shipped loader and WebAssembly module. Only the DOM is stubbed.
const element = () => ({ value: "", style: {}, append() {}, appendChild() {} });
const fields = {};
const document = {
  getElementById: id => fields[id] ??= element(),
  createElement: element
};
const page = { document, window: { scrollTo() {} } };

before(async () => {
  const html = readFileSync(require.resolve("../index.html"), "utf8");
  const script = html.match(/<script>([\s\S]*?)<\/script>/)[1];
  page.Module = require("../student.js");
  const ready = new Promise(resolve => { page.Module.onRuntimeInitialized = resolve; });
  vm.runInNewContext(script, page);
  await ready;
});

beforeEach(() => {
  page.Module._clearAll();
  page.resetForm();
});

function save(roll, marks) {
  fields.roll.value = String(roll);
  fields.name.value = "Ada";
  fields.marks.value = String(marks);
  page.saveStudent();
}

test("invalid roll numbers cannot become a different student's roll", () => {
  for (const roll of ["", 0, -1, 1.9, 4294967297]) {
    save(roll, 80);
    assert.equal(page.Module._getCount(), 0, "roll " + roll);
  }
});

test("missing, fractional and out-of-range marks are rejected", () => {
  for (const marks of ["", -1, 101, -0.5, 75.5, 100.9, 4294967296]) {
    save(1, marks);
    assert.equal(page.Module._getCount(), 0, "marks " + marks);
  }
});

test("valid boundaries are stored exactly", () => {
  for (const [roll, marks] of [[1, 0], [2147483647, 100]]) {
    save(roll, marks);
    assert.equal(page.Module._searchStudent(roll), 1);
    assert.equal(page.Module._getFoundMarks(), marks);
  }
});

test("search rejects values that would otherwise match roll 1", () => {
  save(1, 80);
  for (const roll of [1.9, 4294967297]) {
    document.getElementById("searchRoll").value = String(roll);
    document.getElementById("searchResult").textContent = "";
    page.searchStudent();
    assert.match(fields.searchResult.textContent || "", /valid roll number/i);
    assert.equal(page.Module._getFoundRoll(), 0);
  }
  fields.searchRoll.value = "1";
  page.searchStudent();
  assert.equal(page.Module._getFoundRoll(), 1);
});

test("a rejected edit preserves the record and can be corrected", () => {
  save(1, 80);
  page.editStudent(1);
  save(2, 100.9);
  assert.equal(page.Module._getEditingRoll(), 1);
  assert.equal(page.Module._searchStudent(1), 1);
  assert.equal(page.Module._getFoundMarks(), 80);
  assert.equal(fields.marks.value, "100.9");
  save(2, 100);
  assert.equal(page.Module._getCount(), 1);
  assert.equal(page.Module._searchStudent(2), 1);
  assert.equal(page.Module._getFoundMarks(), 100);
});
