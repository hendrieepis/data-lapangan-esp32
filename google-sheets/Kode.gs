// Tempel di Google Sheets: Extensions, Apps Script.
const KUNCI = "ganti-dengan-kata-acak";

function doPost(e) {
  const p = e.parameter;
  if (p.kunci !== KUNCI) return jawab("ditolak");
  SpreadsheetApp.getActive().getSheets()[0].appendRow([
    new Date(p.waktu * 1000), p.alat, p.versi, p.kejadian, Number(p.nilai),
  ]);
  return jawab("ok");
}

function jawab(teks) {
  return ContentService.createTextOutput(teks);
}
