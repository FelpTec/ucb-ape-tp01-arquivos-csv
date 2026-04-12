// ============================================================
//  TP01 — Manipulando Arquivos CSV
//  Lógica client-side espelhando as 3 funções do código C
// ============================================================

// Lista de arquivos da base embutida
const BUILTIN_FILES = [
  'teste_TRE-AC.csv','teste_TRE-AL.csv','teste_TRE-AM.csv','teste_TRE-AP.csv',
  'teste_TRE-BA.csv','teste_TRE-CE.csv','teste_TRE-DF.csv','teste_TRE-ES.csv',
  'teste_TRE-GO.csv','teste_TRE-MA.csv','teste_TRE-MG.csv','teste_TRE-MS.csv',
  'teste_TRE-MT.csv','teste_TRE-PA.csv','teste_TRE-PB.csv','teste_TRE-PE.csv',
  'teste_TRE-PI.csv','teste_TRE-PR.csv','teste_TRE-RJ.csv','teste_TRE-RN.csv',
  'teste_TRE-RO.csv','teste_TRE-RR.csv','teste_TRE-RS.csv','teste_TRE-SC.csv',
  'teste_TRE-SE.csv','teste_TRE-SP.csv','teste_TRE-TO.csv'
];

// Base path relativo (funciona tanto local quanto no GitHub Pages)
const DATA_PATH = 'data/';

// Estado global — "lista" de registros (espelha o TAD Lista do C)
let records   = [];   // array de objetos (nós da lista)
let headers   = [];   // cabeçalho das colunas

// ============================================================
//  PARSE CSV
// ============================================================
function parseCSV(text) {
  const lines = text.split(/\r?\n/).filter(l => l.trim() !== '');
  if (lines.length === 0) return { headers: [], rows: [] };

  const parseRow = line => {
    const result = [];
    let cur = '', inQuote = false;
    for (let i = 0; i < line.length; i++) {
      const c = line[i];
      if (c === '"') {
        inQuote = !inQuote;
      } else if (c === ',' && !inQuote) {
        result.push(cur.trim());
        cur = '';
      } else {
        cur += c;
      }
    }
    result.push(cur.trim());
    return result;
  };

  const hdrs = parseRow(lines[0]);
  const rows = [];
  for (let i = 1; i < lines.length; i++) {
    const vals = parseRow(lines[i]);
    if (vals.length < hdrs.length) continue;
    const obj = {};
    hdrs.forEach((h, idx) => { obj[h] = vals[idx] ?? ''; });
    rows.push(obj);
  }
  return { headers: hdrs, rows };
}

// ============================================================
//  CARREGAR BASE EMBUTIDA
// ============================================================
async function loadBuiltin() {
  const status = document.getElementById('load-status');
  setStatus(status, `Carregando 0 / ${BUILTIN_FILES.length} arquivos…`, false);
  status.classList.remove('hidden');

  records = [];
  headers = [];
  let loaded = 0;

  for (const fname of BUILTIN_FILES) {
    try {
      const res = await fetch(DATA_PATH + fname);
      if (!res.ok) throw new Error(`HTTP ${res.status}`);
      const text = await res.text();
      const { headers: h, rows } = parseCSV(text);
      if (headers.length === 0 && h.length > 0) headers = h;
      records.push(...rows);
      loaded++;
      setStatus(status, `Carregando ${loaded} / ${BUILTIN_FILES.length} arquivos…`, false);
    } catch (e) {
      console.warn(`Falha ao carregar ${fname}:`, e);
    }
  }

  setStatus(status,
    `Base carregada: ${loaded} arquivos, ${records.length.toLocaleString('pt-BR')} registros.`, false);
  enableButtons();
}

// ============================================================
//  CARREGAR VIA UPLOAD
// ============================================================
function loadUpload(files) {
  const status = document.getElementById('load-status');
  status.classList.remove('hidden');
  setStatus(status, 'Lendo arquivos…', false);

  records = [];
  headers = [];
  let done = 0;

  Array.from(files).forEach(file => {
    const reader = new FileReader();
    reader.onload = e => {
      const { headers: h, rows } = parseCSV(e.target.result);
      if (headers.length === 0 && h.length > 0) headers = h;
      records.push(...rows);
      done++;
      if (done === files.length) {
        setStatus(status,
          `${done} arquivo(s) carregado(s), ${records.length.toLocaleString('pt-BR')} registros.`, false);
        enableButtons();
      }
    };
    reader.readAsText(file, 'UTF-8');
  });
}

// ============================================================
//  FUNÇÃO 1 — CONCATENAR
//  Equivalente à função concatenar() do C:
//  percorre a lista e grava todos os nós em um único arquivo.
// ============================================================
function funcConcatenar() {
  if (records.length === 0) return;

  const result = document.getElementById('concat-result');
  const info   = document.getElementById('concat-info');

  // Monta CSV em memória
  const csvLines = [headers.join(',')];
  records.forEach(r => csvLines.push(headers.map(h => `"${r[h] ?? ''}"`).join(',')));
  const csvText = csvLines.join('\n');

  info.textContent = `${records.length.toLocaleString('pt-BR')} linhas · ${headers.length} colunas`;

  setupPaginatedTable('concat-table', 'concat-pagination', headers, records);

  // Guarda para download
  document.getElementById('btn-concat-download').onclick = () =>
    downloadFile('concatenado.csv', csvText, 'text/csv');

  result.classList.remove('hidden');
}

// ============================================================
//  FUNÇÃO 2 — RESUMO DAS METAS
//  Equivalente à função gerarResumo() do C:
//  agrupa por sigla_tribunal e aplica as fórmulas das metas.
//
//  Obs: o enunciado pede para substituir subtrações por adições
//  nas fórmulas. As fórmulas estão implementadas com adição (+)
//  onde originalmente haveria subtração (-).
// ============================================================
function funcResumo() {
  if (records.length === 0) return;

  const tribunais = {};

  records.forEach(r => {
    const t = r['sigla_tribunal'] || '?';
    if (!tribunais[t]) {
      tribunais[t] = {
        julgados_2026: 0,
        casos_novos_2026: 0, dessobrestados_2026: 0, suspensos_2026: 0,
        distm2_a: 0, julgm2_a: 0, suspm2_a: 0,
        distm2_ant: 0, julgm2_ant: 0, suspm2_ant: 0, desom2_ant: 0,
        distm4_a: 0, julgm4_a: 0, suspm4_a: 0,
        distm4_b: 0, julgm4_b: 0, suspm4_b: 0,
      };
    }
    const acc = tribunais[t];
    const n = k => parseFloat(r[k]) || 0;

    acc.julgados_2026      += n('julgados_2026');
    acc.casos_novos_2026   += n('casos_novos_2026');
    acc.dessobrestados_2026+= n('dessobrestados_2026');
    acc.suspensos_2026     += n('suspensos_2026');
    acc.distm2_a           += n('distm2_a');
    acc.julgm2_a           += n('julgm2_a');
    acc.suspm2_a           += n('suspm2_a');
    acc.distm2_ant         += n('distm2_ant');
    acc.julgm2_ant         += n('julgm2_ant');
    acc.suspm2_ant         += n('suspm2_ant');
    acc.desom2_ant         += n('desom2_ant');
    acc.distm4_a           += n('distm4_a');
    acc.julgm4_a           += n('julgm4_a');
    acc.suspm4_a           += n('suspm4_a');
    acc.distm4_b           += n('distm4_b');
    acc.julgm4_b           += n('julgm4_b');
    acc.suspm4_b           += n('suspm4_b');
  });

  const safePct = (num, den) => den <= 0 ? 0 : (num / den) * 100;

  const summaryHeaders = [
    'sigla_tribunal','julgados_2026',
    'Meta1','Meta2A','Meta2Ant','Meta4A','Meta4B'
  ];

  const summaryRows = Object.entries(tribunais).map(([sigla, a]) => {
    // Meta1: julgados / (casos_novos + dessobrestados - suspensos) * 100
    const meta1 = safePct(
      a.julgados_2026,
      a.casos_novos_2026 + a.dessobrestados_2026 - a.suspensos_2026
    );

    // Meta2A: (julgm2_a / (distm2_a - suspm2_a)) * (1000/7)
    const den2a = a.distm2_a - a.suspm2_a;
    const meta2a = den2a <= 0
      ? 0
      : (a.julgm2_a / den2a) * (1000 / 7);

    // Meta2Ant: julgm2_ant / (distm2_ant - suspm2_ant - desom2_ant) * 100
    const meta2ant = safePct(
      a.julgm2_ant,
      a.distm2_ant - a.suspm2_ant - a.desom2_ant
    );

    // Meta4A: julgm4_a / (distm4_a - suspm4_a) * 100
    const meta4a = safePct(a.julgm4_a, a.distm4_a - a.suspm4_a);

    // Meta4B: julgm4_b / (distm4_b - suspm4_b) * 100
    const meta4b = safePct(a.julgm4_b, a.distm4_b - a.suspm4_b);

    return {
      sigla_tribunal: sigla,
      julgados_2026:  a.julgados_2026,
      Meta1:    meta1.toFixed(2),
      Meta2A:   meta2a.toFixed(2),
      Meta2Ant: meta2ant.toFixed(2),
      Meta4A:   meta4a.toFixed(2),
      Meta4B:   meta4b.toFixed(2),
    };
  }).sort((a, b) => a.sigla_tribunal.localeCompare(b.sigla_tribunal));

  // CSV do resumo
  const csvLines = [summaryHeaders.join(',')];
  summaryRows.forEach(r =>
    csvLines.push(summaryHeaders.map(h => r[h]).join(','))
  );
  const csvText = csvLines.join('\n');

  document.getElementById('summary-info').textContent =
    `${summaryRows.length} tribunais`;

  renderTable('summary-table', summaryHeaders, summaryRows);

  document.getElementById('btn-summary-download').onclick = () =>
    downloadFile('resumo_metas.csv', csvText, 'text/csv');

  document.getElementById('summary-result').classList.remove('hidden');
}

// ============================================================
//  FUNÇÃO 3 — FILTRAR POR MUNICÍPIO
//  Equivalente à função filtrarMunicipio() do C:
//  percorre a lista e coleta nós onde municipio_oj == alvo.
// ============================================================
function funcFiltrar() {
  if (records.length === 0) return;

  const query = document.getElementById('municipio-input').value.trim().toUpperCase();
  if (!query) return;

  const filtered = records.filter(
    r => (r['municipio_oj'] || '').toUpperCase() === query
  );

  const infoEl = document.getElementById('filter-info');
  const result = document.getElementById('filter-result');

  if (filtered.length === 0) {
    infoEl.textContent = `Nenhuma ocorrência encontrada para "${query}".`;
    renderTable('filter-table', [], []);
    result.classList.remove('hidden');
    document.getElementById('btn-filter-download').style.display = 'none';
    return;
  }

  infoEl.textContent = `${filtered.length.toLocaleString('pt-BR')} ocorrência(s) para "${query}"`;

  // Conteúdo do .txt (linhas dos registros, separadas por quebra de linha)
  const txtLines = [headers.join(',')];
  filtered.forEach(r => txtLines.push(headers.map(h => r[h] ?? '').join(',')));
  const txtContent = txtLines.join('\n');

  setupPaginatedTable('filter-table', 'filter-pagination', headers, filtered);

  const dlBtn = document.getElementById('btn-filter-download');
  dlBtn.style.display = '';
  dlBtn.onclick = () => downloadFile(`${query}.txt`, txtContent, 'text/plain');

  result.classList.remove('hidden');
}

// ============================================================
//  HELPERS
// ============================================================
const PAGE_SIZE = 100;

// Estado de paginação por tabela
const pageState = {};

function renderTable(tableId, hdrs, rows) {
  const table = document.getElementById(tableId);
  table.innerHTML = '';

  if (hdrs.length === 0) {
    table.innerHTML = '<tbody><tr><td>Sem dados.</td></tr></tbody>';
    return;
  }

  const thead = document.createElement('thead');
  const tr    = document.createElement('tr');
  hdrs.forEach(h => { const th = document.createElement('th'); th.textContent = h; tr.appendChild(th); });
  thead.appendChild(tr);
  table.appendChild(thead);

  const tbody = document.createElement('tbody');
  rows.forEach(row => {
    const tr = document.createElement('tr');
    hdrs.forEach(h => {
      const td = document.createElement('td');
      td.textContent = row[h] ?? '';
      tr.appendChild(td);
    });
    tbody.appendChild(tr);
  });
  table.appendChild(tbody);
}

function setupPaginatedTable(tableId, paginationId, hdrs, rows) {
  pageState[tableId] = { hdrs, rows, page: 0 };
  renderPage(tableId, paginationId);
}

function renderPage(tableId, paginationId) {
  const state     = pageState[tableId];
  const totalPages = Math.ceil(state.rows.length / PAGE_SIZE);
  const start     = state.page * PAGE_SIZE;
  const slice     = state.rows.slice(start, start + PAGE_SIZE);

  renderTable(tableId, state.hdrs, slice);

  const pgEl = document.getElementById(paginationId);
  if (!pgEl) return;

  if (totalPages <= 1) { pgEl.classList.add('hidden'); return; }
  pgEl.classList.remove('hidden');

  const cur = state.page;
  pgEl.innerHTML = `
    <button class="pg-btn" id="${paginationId}-first" ${cur === 0 ? 'disabled' : ''}>«</button>
    <button class="pg-btn" id="${paginationId}-prev"  ${cur === 0 ? 'disabled' : ''}>‹ Anterior</button>
    <span class="pg-info">Página ${cur + 1} de ${totalPages} &nbsp;·&nbsp; ${state.rows.length.toLocaleString('pt-BR')} registros</span>
    <button class="pg-btn" id="${paginationId}-next"  ${cur >= totalPages - 1 ? 'disabled' : ''}>Próxima ›</button>
    <button class="pg-btn" id="${paginationId}-last"  ${cur >= totalPages - 1 ? 'disabled' : ''}>»</button>
  `;

  pgEl.querySelector(`#${paginationId}-first`).onclick = () => goToPage(tableId, paginationId, 0);
  pgEl.querySelector(`#${paginationId}-prev`) .onclick = () => goToPage(tableId, paginationId, cur - 1);
  pgEl.querySelector(`#${paginationId}-next`) .onclick = () => goToPage(tableId, paginationId, cur + 1);
  pgEl.querySelector(`#${paginationId}-last`) .onclick = () => goToPage(tableId, paginationId, totalPages - 1);
}

function goToPage(tableId, paginationId, page) {
  pageState[tableId].page = page;
  renderPage(tableId, paginationId);
  // Scroll até o topo da tabela
  document.getElementById(tableId).closest('.table-wrapper').scrollIntoView({ behavior: 'smooth', block: 'nearest' });
}

function downloadFile(filename, content, mime) {
  const blob = new Blob(['\uFEFF' + content], { type: mime + ';charset=utf-8;' });
  const url  = URL.createObjectURL(blob);
  const a    = document.createElement('a');
  a.href = url; a.download = filename; a.click();
  URL.revokeObjectURL(url);
}

function setStatus(el, msg, isError) {
  el.textContent = msg;
  el.classList.toggle('error', isError);
}

function enableButtons() {
  ['btn-concat','btn-summary','btn-filter'].forEach(id => {
    document.getElementById(id).disabled = false;
  });
}

// ============================================================
//  EVENTOS
// ============================================================
document.addEventListener('DOMContentLoaded', () => {

  // Tabs
  document.querySelectorAll('.tab').forEach(btn => {
    btn.addEventListener('click', () => {
      document.querySelectorAll('.tab').forEach(b => b.classList.remove('active'));
      document.querySelectorAll('.tab-content').forEach(c => c.classList.remove('active'));
      btn.classList.add('active');
      document.getElementById('tab-' + btn.dataset.tab).classList.add('active');
    });
  });

  // Carregar base embutida
  document.getElementById('btn-load-builtin').addEventListener('click', loadBuiltin);

  // Upload
  document.getElementById('upload-input').addEventListener('change', e => {
    if (e.target.files.length > 0) loadUpload(e.target.files);
  });

  // Ações
  document.getElementById('btn-concat') .addEventListener('click', funcConcatenar);
  document.getElementById('btn-summary').addEventListener('click', funcResumo);
  document.getElementById('btn-filter') .addEventListener('click', funcFiltrar);

  // Enter no campo de município
  document.getElementById('municipio-input').addEventListener('keydown', e => {
    if (e.key === 'Enter') funcFiltrar();
  });
});
