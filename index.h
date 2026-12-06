<!DOCTYPE html>
<html lang="it">
<head>
<meta charset="UTF-8" />
<meta name="viewport" content="width=device-width, initial-scale=1.0" />
<title>Scuolabus Marano Equo – Sistema Integrato</title>
<script src="https://cdn.tailwindcss.com">
</script>
<link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.4/dist/leaflet.css" />
<script src="https://unpkg.com/leaflet@1.9.4/dist/leaflet.js">
</script>
<script src="https://cdnjs.cloudflare.com/ajax/libs/qrcodejs/1.0.0/qrcode.min.js">
</script>
<script src="https://unpkg.com/html5-qrcode@2.3.8/html5-qrcode.min.js">
</script>
<!-- FIREBASE COMPAT SDK -->
<script src="https://www.gstatic.com/firebasejs/10.14.1/firebase-app-compat.js">
</script>
<script src="https://www.gstatic.com/firebasejs/10.14.1/firebase-auth-compat.js">
</script>
<script src="https://www.gstatic.com/firebasejs/10.14.1/firebase-firestore-compat.js">
</script>
<script src="https://www.gstatic.com/firebasejs/10.14.1/firebase-database-compat.js">
</script>
<style> .map-box { width: 100%; min-height: 360px; border-radius: 0.75rem; z-index: 10; } @media print { header, nav, #view-genitori, #view-autista, #comune-lock, #comune-panel > :not(:last-child), #print-area ~ button { display: none !important; } body { background: #ffffff !important; } #view-comune, #comune-panel, #print-area { display: grid !important; grid-template-columns: repeat(2, minmax(0, 1fr)) !important; gap: 12px !important; } .qr-card { break-inside: avoid; page-break-inside: avoid; background: #ffffff !important; border: 1px solid #cbd5e1 !important; } } </style>
</head>
<body class="bg-slate-50 text-slate-800 antialiased min-h-screen flex flex-col">
<!-- TOP NAVBAR -->
<header class="bg-slate-900 text-white shadow-md sticky top-0 z-50">
<div class="max-w-6xl mx-auto px-4 py-3 flex flex-wrap items-center justify-between gap-3">
<div class="flex items-center gap-3">
<div class="bg-amber-400 text-slate-950 font-black px-3 py-1.5 rounded-xl text-lg tracking-tight shadow-sm"> 🚌 BUS </div>
<div>
<h1 class="font-bold text-base sm:text-lg leading-tight">Scuolabus Marano Equo</h1>
<p class="text-xs text-slate-400">Comune · Autista · Genitori</p>
</div>
</div>
<div class="flex items-center gap-2 flex-wrap">
<div id="db-status" class="flex items-center gap-2 text-xs bg-slate-800 border border-slate-700 px-3 py-1.5 rounded-full">
<span id="db-dot" class="w-2.5 h-2.5 rounded-full bg-amber-400 animate-pulse">
</span>
<span id="db-text">Connessione...</span>
</div>

</div>
</div>
<!-- ROLE SWITCHER -->
<nav class="bg-slate-800/90 border-t border-slate-700/80">
<div class="max-w-6xl mx-auto px-4 flex gap-1 sm:gap-2 overflow-x-auto py-2">
<button onclick="switchRole('genitori')" id="tab-genitori" class="role-tab px-4 py-2 rounded-lg text-sm font-semibold transition flex items-center gap-2 whitespace-nowrap bg-amber-400 text-slate-950"> 👨‍👩‍👧 Area Genitori </button>
<button onclick="switchRole('autista')" id="tab-autista" class="role-tab px-4 py-2 rounded-lg text-sm font-semibold transition flex items-center gap-2 whitespace-nowrap text-slate-300 hover:bg-slate-700"> 🚍 Area Autista </button>
<button onclick="switchRole('comune')" id="tab-comune" class="role-tab px-4 py-2 rounded-lg text-sm font-semibold transition flex items-center gap-2 whitespace-nowrap text-slate-300 hover:bg-slate-700"> 🏛️ Area Comune </button>
</div>
</nav>
</header>
<!-- MAIN CONTAINER -->
<main class="max-w-6xl w-full mx-auto px-4 py-6 flex-1">
<!-- GLOBAL BANNER CORSA ATTIVA -->
<div class="bg-white border border-slate-200 rounded-2xl p-4 mb-6 shadow-sm flex flex-wrap items-center justify-between gap-4">
<div class="flex items-center gap-3">
<span class="text-2xl" id="corsa-icon">🌅</span>
<div>
<div class="flex items-center gap-2 flex-wrap">
<span class="text-xs font-semibold uppercase tracking-wider text-slate-400">Corsa Attiva</span>
<span id="corsa-status-badge" class="text-[11px] font-bold px-2.5 py-0.5 rounded-full bg-emerald-100 text-emerald-800">IN CORSO</span>
</div>
<div class="font-bold text-slate-900 text-base" id="corsa-label">Andata – Mattina</div>
</div>
</div>
<div class="flex items-center gap-3 flex-wrap text-sm">
<div class="bg-slate-100 px-3 py-1.5 rounded-xl">
<span class="text-slate-500">Alunni iscritti:</span>
<strong id="stat-tot" class="text-slate-900 ml-1">0</strong>
</div>
<div class="bg-emerald-50 text-emerald-800 px-3 py-1.5 rounded-xl border border-emerald-200">
<span>Registrati corsa:</span>
<strong id="stat-reg" class="ml-1">0</strong>
</div>

</div>
</div>

<!-- ==================== 1. AREA GENITORI ==================== -->
<section id="view-genitori" class="space-y-6">
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm">
<div class="flex flex-wrap items-center justify-between gap-2 mb-1">
<h2 class="text-lg font-bold text-slate-900">Accesso Riservato Genitori</h2>
<span class="text-xs font-semibold bg-emerald-50 text-emerald-800 border border-emerald-200 px-3 py-1 rounded-full">🔒 Accesso singolo per codice tessera</span>
</div>
<p class="text-sm text-slate-500 mb-4">Per tutelare la privacy di ogni famiglia, inserisci il <strong>codice tessera del tuo figlio</strong> e il <strong>PIN assegnato dall'amministratore</strong>.</p>
<div class="grid grid-cols-1 sm:grid-cols-3 gap-3">
<input type="text" id="parent-code-input" onkeydown="if(event.key==='Enter') loginParent()" placeholder="Codice tessera figlio" class="border border-slate-300 rounded-xl px-3.5 py-2.5 text-sm uppercase focus:outline-none focus:ring-2 focus:ring-amber-400" />
<input type="password" inputmode="numeric" id="parent-pin-input" onkeydown="if(event.key==='Enter') loginParent()" placeholder="PIN genitore (dall'amministratore)" class="border border-slate-300 rounded-xl px-3.5 py-2.5 text-sm tracking-widest focus:outline-none focus:ring-2 focus:ring-amber-400" />
<button onclick="loginParent()" class="bg-slate-900 hover:bg-slate-800 text-white font-semibold rounded-xl px-4 py-2.5 text-sm transition"> Visualizza Stato del Figlio </button>
</div>
<p id="parent-login-error" class="hidden text-xs font-semibold text-rose-700 bg-rose-50 border border-rose-200 rounded-xl px-3.5 py-2 mt-3"></p>
</div>
<div id="parent-dashboard" class="hidden grid-cols-1 lg:grid-cols-3 gap-6">
<!-- Scheda Alunno -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-4">
<div class="flex items-start justify-between">
<div>
<span id="p-badge-code" class="text-xs font-mono font-bold bg-amber-100 text-amber-900 px-2.5 py-1 rounded-lg">ME-001</span>
<h3 id="p-name" class="text-xl font-bold text-slate-900 mt-2">Nome Alunno</h3>
<p id="p-school" class="text-sm text-slate-500">Scuola Primaria</p>
</div>
</div>
<div class="border-t border-slate-100 pt-3 space-y-2 text-sm">
<div class="flex justify-between">
<span class="text-slate-500">Fermata abituale:</span>
<span id="p-stop" class="font-semibold text-slate-800 text-right">-</span>
</div>
<div id="p-alt-stop-row" class="hidden justify-between bg-amber-50 border border-amber-200 rounded-lg px-2.5 py-1.5">
<span class="text-amber-900 font-medium text-xs">⚠️ Discesa oggi:</span>
<span id="p-alt-stop-val" class="font-bold text-amber-950 text-xs text-right">-</span>
</div>
<div class="flex justify-between">
<span class="text-slate-500">Stato corsa attuale:</span>
<span id="p-status" class="font-bold text-amber-600">In attesa</span>
</div>
<div class="flex justify-between">
<span class="text-slate-500">Ultimo aggiornamento:</span>
<span id="p-time" class="text-slate-700">-</span>
</div>
</div>
<!-- CAMBIO FERMATA ECCEZIONALE -->
<div class="bg-amber-50/80 border border-amber-200 rounded-xl p-3.5 space-y-2.5">
<div class="flex items-center justify-between">
<span class="text-xs font-bold text-amber-950 uppercase tracking-wide">📍 Cambio Fermata Eccezionale</span>
</div>
<p class="text-xs text-amber-800">Solo per oggi e solo tra le fermate ufficiali del percorso dello scuolabus:</p>
<select id="p-alt-stop-select" class="w-full border border-amber-300 rounded-lg px-2.5 py-2 text-xs bg-white font-medium text-slate-800 focus:outline-none focus:ring-2 focus:ring-amber-400">
</select>
<input type="text" id="p-alt-note" placeholder="Nota per l'autista (es. Oggi scende dalla nonna)" class="w-full border border-amber-300 rounded-lg px-2.5 py-1.5 text-xs bg-white focus:outline-none focus:ring-2 focus:ring-amber-400" />
<div class="flex gap-2">
<button onclick="sendExceptionalStop()" class="flex-1 bg-amber-500 hover:bg-amber-600 text-slate-950 font-bold py-2 px-3 rounded-lg text-xs transition shadow-sm"> Invia all'Autista </button>
<button id="btn-cancel-alt-stop" onclick="cancelExceptionalStop()" class="hidden bg-white hover:bg-rose-50 text-rose-700 border border-rose-200 font-semibold py-2 px-2.5 rounded-lg text-xs transition"> Annulla </button>
</div>
<p id="p-alt-feedback" class="text-xs font-semibold text-emerald-700 hidden">
</p>
</div>
<div class="bg-blue-50 border border-blue-200 rounded-xl p-3.5 space-y-1.5">
<div class="text-xs font-semibold text-blue-700 uppercase">Arrivo stimato alla fermata</div>
<div id="p-eta" class="text-lg font-extrabold text-blue-950 mt-0.5">In calcolo...</div>
<div id="p-dist" class="text-xs text-blue-700 mt-0.5">Posizione GPS live</div>
<div id="p-gps-last-fix" class="text-[11px] text-blue-800 font-medium">🕒 Ultimo fix GPS: In attesa</div>
<div class="pt-1.5 mt-1.5 border-t border-blue-200/80 text-xs text-blue-950">
<span class="font-semibold text-blue-800">🛣️ Strada attuale bus:</span>
<span id="p-bus-street" class="font-bold">In rilevazione...</span>
</div>
</div>
<div id="p-prox-alert-box" class="bg-emerald-50 border border-emerald-200 rounded-xl p-3.5 space-y-2 transition">
<div class="flex items-center justify-between gap-2">
<span class="text-xs font-bold text-emerald-900 uppercase">🔔 Avviso entro 500 metri</span>
<span id="p-prox-status" class="text-[11px] font-bold px-2 py-0.5 rounded-full bg-emerald-100 text-emerald-800">Attivo</span>
</div>
<p id="p-prox-message" class="text-xs text-emerald-950 font-medium">Ti avviseremo quando lo scuolabus sarà a 500 m o meno dalla fermata scelta.</p>
<div class="flex items-center justify-between gap-2 pt-1">
<button type="button" id="btn-enable-browser-notif" onclick="requestParentProximityNotificationPermission()" class="text-[11px] font-semibold bg-white hover:bg-emerald-100 text-emerald-900 border border-emerald-300 px-2.5 py-1 rounded-lg transition"> 🔔 Abilita Notifiche </button>
<button type="button" onclick="resetProximityAlertTrigger()" class="text-[11px] font-semibold bg-white hover:bg-slate-100 text-slate-700 border border-slate-200 px-2.5 py-1 rounded-lg transition"> ↺ Ripristina Avviso </button>
</div>
</div>
<div class="pt-2 flex flex-col items-center border-t border-slate-100">
<span class="text-xs text-slate-400 mb-2">QR Code personale alunno</span>
<div id="p-qrcode" class="p-2 bg-white border border-slate-200 rounded-xl flex items-center justify-center min-h-[126px] min-w-[126px]">
</div>
</div>
</div>
<!-- Mappa Live -->
<div class="lg:col-span-2 bg-white rounded-2xl border border-slate-200 p-5 shadow-sm flex flex-col">
<div class="flex flex-wrap items-center justify-between gap-2 mb-3">
<div>
<h3 class="font-bold text-slate-900">Posizione Scuolabus & Percorso Live</h3>
<p class="text-xs text-slate-500">Marano Equo (RM) · Aggiornamento in tempo reale</p>
</div>
<div class="flex items-center gap-1.5 flex-wrap">
<button type="button" onclick="centerMapOnBus()" class="text-xs font-semibold bg-amber-100 hover:bg-amber-200 text-amber-950 px-2.5 py-1 rounded-full transition"> 🎯 Centra Bus </button>
<button type="button" onclick="switchMapTileLayer('voyager')" class="text-xs font-semibold bg-slate-100 hover:bg-slate-200 text-slate-700 px-2.5 py-1 rounded-full transition"> 🗺️ Strade </button>
<button type="button" onclick="switchMapTileLayer('osm')" class="text-xs font-semibold bg-slate-100 hover:bg-slate-200 text-slate-700 px-2.5 py-1 rounded-full transition"> 🌍 OSM </button>
<span id="map-tile-status" class="text-[11px] font-mono bg-slate-50 border border-slate-200 text-slate-600 px-2.5 py-1 rounded-full">Strade: in attesa</span>
<span id="bus-live-badge" class="text-xs font-semibold bg-slate-100 text-slate-600 px-3 py-1 rounded-full"> GPS in attesa </span>
</div>
</div>
<div id="parent-map" class="map-box flex-1">
</div>
</div>
</div>
</section>
<!-- ==================== 2. AREA AUTISTA ==================== -->
<section id="view-autista" class="hidden space-y-6">
<div id="autista-lock" class="bg-white rounded-2xl border border-slate-200 p-6 max-w-md mx-auto text-center shadow-sm space-y-4">
<div class="text-3xl">🚍</div>
<h2 class="text-lg font-bold text-slate-900">Accesso Riservato Autista</h2>
<p class="text-sm text-slate-500">Solo l'autista e il Comune possono accedere a questa sezione. Inserisci il PIN Autista impostato dal Comune.</p>
<input type="password" id="autista-pin" onkeydown="if(event.key==='Enter') unlockAutista()" placeholder="PIN Autista" class="w-full border border-slate-300 rounded-xl px-4 py-2 text-center text-sm tracking-widest" />
<button onclick="unlockAutista()" class="w-full bg-slate-900 hover:bg-slate-800 text-white font-semibold py-2.5 rounded-xl text-sm transition"> Entra come Autista </button>
</div>
<div id="autista-panel" class="hidden space-y-6">
<!-- Controlli GPS & Corsa -->
<div class="grid grid-cols-1 md:grid-cols-2 gap-6">
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-4">
<div class="flex items-center justify-between">
<h2 class="text-lg font-bold text-slate-900">Trasmissione GPS Scuolabus</h2>
<span id="driver-gps-state" class="text-xs font-bold px-2.5 py-1 rounded-full bg-slate-100 text-slate-600">SPENTO</span>
</div>
<p class="text-sm text-slate-500">Attiva il GPS reale del telefono oppure avvia la simulazione lungo il percorso di Marano Equo per collaudare l'app.</p>
<div class="flex flex-wrap gap-2">
<button onclick="toggleRealGPS()" id="btn-real-gps" class="flex-1 bg-emerald-600 hover:bg-emerald-700 text-white font-semibold py-2.5 px-4 rounded-xl text-sm transition"> 📍 Avvia GPS Reale </button>
<button onclick="toggleSimGPS()" id="btn-sim-gps" class="flex-1 bg-amber-400 hover:bg-amber-500 text-slate-950 font-semibold py-2.5 px-4 rounded-xl text-sm transition"> 🚌 Simula Percorso Bus </button>
<div class="w-full grid grid-cols-1 sm:grid-cols-2 gap-2 pt-1 border-t border-slate-100">
<button type="button" onclick="setCorsaFromDriver('andata')" id="btn-driver-corsa-andata" class="px-3 py-2 rounded-xl text-xs font-bold bg-sky-100 hover:bg-sky-200 text-sky-950 border border-sky-200 transition"> 🌅 Corsa Andata (Mattina) </button>
<button type="button" onclick="setCorsaFromDriver('ritorno')" id="btn-driver-corsa-ritorno" class="px-3 py-2 rounded-xl text-xs font-bold bg-amber-100 hover:bg-amber-200 text-amber-950 border border-amber-300 transition"> 🌇 Corsa Ritorno (Pomeriggio) </button>
</div>
<button onclick="terminaCorsaFirebase()" id="btn-driver-end-corsa" class="w-full bg-rose-600 hover:bg-rose-700 text-white font-bold py-2.5 px-4 rounded-xl text-sm transition"> 🏁 Termina Corsa & Sincronizza Firebase </button>
</div>
<div class="text-xs text-slate-500 bg-slate-50 p-3 rounded-xl space-y-1" id="driver-coords-wrap">
<div class="font-mono" id="driver-coords"> Lat: 41.9942 · Lng: 13.0165 (Marano Equo) </div>
<div class="font-sans text-slate-800 font-semibold" id="driver-bus-street">🛣️ Strada attuale: In rilevazione...</div>
<div class="font-sans text-slate-600" id="driver-gps-last-fix">🕒 Ultimo fix GPS: In attesa di segnale</div>
<div class="font-sans text-slate-600" id="driver-gps-detail">📡 Stato sensore: In attesa di avvio</div>
</div>
</div>
<!-- Scanner QR Salita/Discesa -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-4">
<div class="flex items-center justify-between flex-wrap gap-2">
<h2 class="text-lg font-bold text-slate-900">Scansione QR Salita / Discesa</h2>
<div class="flex items-center gap-2">
<button onclick="document.getElementById('qr-file-input').click()" class="bg-slate-100 hover:bg-slate-200 text-slate-800 text-xs font-semibold px-3 py-1.5 rounded-lg"> 🖼️ Foto QR </button>
<button onclick="toggleQRScanner()" id="btn-scanner" class="bg-slate-900 hover:bg-slate-800 text-white text-xs font-semibold px-3 py-1.5 rounded-lg"> 📷 Apri Fotocamera </button>
</div>
<input type="file" id="qr-file-input" accept="image/*" class="hidden" onchange="scanQRFromFile(event)" />
</div>
<div id="qr-reader" class="hidden rounded-xl overflow-hidden border border-slate-200 bg-slate-950">
</div>
<div class="flex gap-2">
<input type="text" id="manual-qr-input" onkeydown="if(event.key==='Enter') processQRScan(this.value)" placeholder="Digita o scansiona codice QR" class="flex-1 border border-slate-300 rounded-xl px-3 py-2 text-sm uppercase" />
<button onclick="processQRScan(document.getElementById('manual-qr-input').value)" class="bg-blue-600 hover:bg-blue-700 text-white font-semibold px-4 py-2 rounded-xl text-sm"> Timbra </button>
</div>

<p id="scan-feedback" class="text-xs font-medium text-slate-500">Pronto per la lettura delle tessere alunni.</p>
<div class="pt-2 border-t border-slate-100 space-y-2">
<div class="flex items-center justify-between gap-2 flex-wrap">
<span class="text-xs font-bold text-slate-800">⚡ Timbratura Automatica QR alla Salita</span>
<span id="auto-qr-mode-badge" class="text-[11px] font-bold px-2 py-0.5 rounded-full bg-emerald-100 text-emerald-800">Attiva (Forza Salita)</span>
</div>
<div class="flex flex-wrap gap-1.5">
<button type="button" onclick="autoBoardStudentByQR('ME-001')" class="text-xs font-semibold bg-amber-50 hover:bg-amber-100 text-amber-950 border border-amber-200 px-2.5 py-1.5 rounded-lg transition"> 🎫 QR Salita ME-001 </button>
<button type="button" onclick="autoBoardStudentByQR('ME-002')" class="text-xs font-semibold bg-amber-50 hover:bg-amber-100 text-amber-950 border border-amber-200 px-2.5 py-1.5 rounded-lg transition"> 🎫 QR Salita ME-002 </button>
<button type="button" onclick="autoBoardNextWaitingStudentQR()" class="text-xs font-semibold bg-emerald-600 hover:bg-emerald-700 text-white px-3 py-1.5 rounded-lg transition"> ⚡ Prossimo Ragazzo in Attesa </button>
</div>
<div id="auto-qr-last-ticket" class="hidden bg-slate-50 border border-slate-200 rounded-xl p-2.5 flex items-center justify-between gap-3">
<div class="text-xs space-y-0.5 min-w-0">
<div id="auto-qr-ticket-title" class="font-bold text-slate-900 truncate">-</div>
<div id="auto-qr-ticket-meta" class="font-mono text-[11px] text-slate-600 truncate">-</div>
</div>
<div id="auto-qr-ticket-canvas" class="bg-white p-1 rounded-lg border border-slate-200 shrink-0"></div>
</div>
</div>
</div>
</div>
<!-- AVVISI CAMBIO FERMATA ECCEZIONALE DAI GENITORI -->
<div id="driver-alt-stops-box" class="hidden bg-amber-50 border-2 border-amber-400 rounded-2xl p-5 shadow-sm">
<div class="flex flex-wrap items-center justify-between gap-2 mb-3">
<div class="flex items-center gap-2">
<span class="text-2xl">📢</span>
<div>
<h3 class="font-bold text-amber-950 text-base">Richieste Cambio Fermata Discesa (Oggi)</h3>
<p class="text-xs text-amber-800">Variazioni straordinarie comunicate dai genitori su fermate del percorso.</p>
</div>
</div>
<span id="alt-stops-count" class="bg-amber-500 text-slate-950 font-bold text-xs px-3 py-1 rounded-full">0 variazioni</span>
</div>
<div id="driver-alt-stops-list" class="grid grid-cols-1 md:grid-cols-2 gap-3">
</div>
</div>
<!-- ALLERTA BAMBINI MANCANTI AL RITORNO -->
<div id="missing-box" class="bg-rose-50 border-2 border-rose-300 rounded-2xl p-5 shadow-sm">
<div class="flex flex-wrap items-center justify-between gap-2 mb-3">
<div class="flex items-center gap-2">
<span class="text-2xl">⚠️</span>
<div>
<h3 class="font-bold text-rose-950 text-base">Controllo Bambini Mancanti (Corsa di Ritorno)</h3>
<p class="text-xs text-rose-700">Elenco automatico degli alunni previsti al ritorno non ancora timbrati a bordo.</p>
</div>
</div>
<span id="missing-count" class="bg-rose-600 text-white font-bold text-xs px-3 py-1 rounded-full">0 mancanti</span>
</div>
<div id="missing-list" class="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-3 gap-3">
</div>
</div>
<!-- Lista Completa Appello Rapido -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm">
<h3 class="font-bold text-slate-900 mb-3">Appello & Timbratura Rapida</h3>
<div class="overflow-x-auto">
<table class="w-full text-left text-sm">
<thead class="bg-slate-50 text-slate-500 text-xs uppercase">
<tr>
<th class="py-2.5 px-3">Codice</th>
<th class="py-2.5 px-3">Alunno</th>
<th class="py-2.5 px-3">Fermata Discesa</th>
<th class="py-2.5 px-3">Stato Corsa</th>
<th class="py-2.5 px-3 text-right">Azioni Rapide</th>
</tr>
</thead>
<tbody id="driver-students-table" class="divide-y divide-slate-100">
</tbody>
</table>
</div>
</div>
</div>
</section>
<!-- ==================== 3. AREA COMUNE ==================== -->
<section id="view-comune" class="hidden space-y-6">
<!-- Login Comune -->
<div id="comune-lock" class="bg-white rounded-2xl border border-slate-200 p-6 max-w-md mx-auto text-center shadow-sm space-y-4">
<div class="text-3xl">🏛️</div>
<h2 class="text-lg font-bold text-slate-900">Accesso Riservato Comune di Marano Equo</h2>
<p class="text-sm text-slate-500">Gestione corse, fermate, PIN e alunni. Puoi entrare subito oppure verificare il PIN attivo qui sotto.</p>
<div class="bg-amber-50 border border-amber-200 rounded-xl px-3.5 py-2.5 text-xs text-amber-950">
PIN Amministratore attivo: <strong id="comune-lock-active-pin" class="font-mono text-sm">8492</strong>
</div>
<input type="text" id="comune-pin" onkeydown="if(event.key==='Enter') unlockComune()" placeholder="PIN Amministratore (opzionale / precompilato)" class="w-full border border-slate-300 rounded-xl px-4 py-2 text-center text-sm font-mono tracking-widest" />
<button onclick="unlockComune()" class="w-full bg-slate-900 hover:bg-slate-800 text-white font-semibold py-2.5 rounded-xl text-sm transition"> Entra come Comune </button>
</div>
<!-- Pannello Comune Sbloccato -->
<div id="comune-panel" class="hidden space-y-6">
<!-- Gestione Corse -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm flex flex-wrap items-center justify-between gap-4">
<div>
<h3 class="font-bold text-slate-900">Gestione Corsa Giornaliera</h3>
<p class="text-xs text-slate-500">Imposta la corsa attiva per autista e genitori oppure azzera presenze e variazioni.</p>
</div>
<div class="flex flex-wrap gap-2">
<button onclick="setCorsa('andata')" class="px-4 py-2 rounded-xl text-sm font-semibold bg-sky-100 text-sky-900 hover:bg-sky-200"> 🌅 Imposta ANDATA </button>
<button onclick="setCorsa('ritorno')" class="px-4 py-2 rounded-xl text-sm font-semibold bg-amber-100 text-amber-900 hover:bg-amber-200"> 🌇 Imposta RITORNO </button>
<button type="button" id="btn-comune-end-corsa" onclick="terminaCorsaFirebase()" class="px-4 py-2 rounded-xl text-sm font-semibold bg-rose-600 hover:bg-rose-700 text-white transition"> 🏁 Termina Corsa </button>
<button onclick="resetPresenze()" class="px-4 py-2 rounded-xl text-sm font-semibold bg-rose-100 text-rose-800 hover:bg-rose-200"> 🔄 Azzera Timbrature & Variazioni </button>
<button onclick="exportProjectBackupJSON()" class="px-4 py-2 rounded-xl text-sm font-semibold bg-emerald-100 text-emerald-900 hover:bg-emerald-200"> 💾 Esporta JSON </button>
<button onclick="resetLocalCache()" class="px-4 py-2 rounded-xl text-sm font-semibold bg-slate-100 text-slate-800 hover:bg-slate-200"> 🗑️ Reset Cache Locale </button>
</div>
</div>
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-3">
<div class="flex flex-wrap items-center justify-between gap-2">
<div>
<h3 class="font-bold text-slate-900">🛡️ Gestione PIN Amministratore (Comune)</h3>
<p class="text-xs text-slate-500">Imposta o rigenera il PIN di accesso per l'Area Comune (4-8 cifre). Valore attuale: <strong id="comune-admin-pin-display" class="font-mono text-slate-900">Azzerato (nessun PIN)</strong></p>
</div>
<span class="text-[11px] font-semibold bg-slate-900 text-amber-300 px-2.5 py-1 rounded-full">Accesso Amministratore</span>
</div>
<div class="flex flex-wrap gap-2 items-center">
<input type="text" inputmode="numeric" maxlength="8" id="comune-admin-pin-input" placeholder="Nuovo PIN Amministratore" class="border border-slate-300 rounded-xl px-3.5 py-2 text-sm font-mono tracking-widest w-full sm:w-56 focus:outline-none focus:ring-2 focus:ring-amber-400" />
<button type="button" onclick="saveAdminPinFromComune()" class="bg-slate-900 hover:bg-slate-800 text-white font-semibold px-4 py-2 rounded-xl text-sm transition"> Salva PIN Amministratore </button>
<button type="button" onclick="generateRandomAdminPinFromComune()" class="bg-amber-100 hover:bg-amber-200 text-amber-950 font-semibold px-3.5 py-2 rounded-xl text-sm transition"> 🎲 Genera Casuale </button>
</div>
<p id="comune-admin-pin-feedback" class="hidden text-xs font-semibold rounded-xl px-3 py-2"></p>
</div>
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-3">
<div class="flex flex-wrap items-center justify-between gap-2">
<div>
<h3 class="font-bold text-slate-900">🔑 Gestione PIN Autista</h3>
<p class="text-xs text-slate-500">Imposta o rigenera il PIN di accesso per l'Area Autista (4-8 cifre). Valore attuale: <strong id="comune-driver-pin-display" class="font-mono text-slate-900">1234</strong></p>
</div>
<span class="text-[11px] font-semibold bg-amber-100 text-amber-950 px-2.5 py-1 rounded-full">Impostato dal Comune</span>
</div>
<div class="flex flex-wrap gap-2 items-center">
<input type="text" inputmode="numeric" maxlength="8" id="comune-driver-pin-input" placeholder="Nuovo PIN Autista (es. 1234)" class="border border-slate-300 rounded-xl px-3.5 py-2 text-sm font-mono tracking-widest w-full sm:w-56 focus:outline-none focus:ring-2 focus:ring-amber-400" />
<button type="button" onclick="saveDriverPinFromComune()" class="bg-slate-900 hover:bg-slate-800 text-white font-semibold px-4 py-2 rounded-xl text-sm transition"> Salva PIN Autista </button>
<button type="button" onclick="generateRandomDriverPinFromComune()" class="bg-amber-100 hover:bg-amber-200 text-amber-950 font-semibold px-3.5 py-2 rounded-xl text-sm transition"> 🎲 Genera Casuale </button>
</div>
<p id="comune-driver-pin-feedback" class="hidden text-xs font-semibold rounded-xl px-3 py-2"></p>
</div>
<!-- Riepilogo Variazioni Eccezionali per il Comune -->
<div id="comune-alt-stops-box" class="hidden bg-amber-50 border border-amber-200 rounded-2xl p-5 shadow-sm">
<h3 class="font-bold text-amber-950 text-sm mb-2">📋 Variazioni Fermata Eccezionali Attive Oggi</h3>
<div id="comune-alt-stops-list" class="space-y-2 text-xs">
</div>
</div>
<div class="grid grid-cols-1 lg:grid-cols-2 gap-6">
<!-- Nuovo Alunno -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-3">
<h3 class="font-bold text-slate-900">Aggiungi Alunno & Genera Tessera QR</h3>
<div class="grid grid-cols-1 sm:grid-cols-2 gap-3">
<input type="text" id="new-st-name" placeholder="Nome e Cognome" class="border border-slate-300 rounded-xl px-3 py-2 text-sm" />
<input type="text" id="new-st-school" placeholder="Scuola (es. Primaria Marano)" class="border border-slate-300 rounded-xl px-3 py-2 text-sm" />
<select id="new-st-stop" class="border border-slate-300 rounded-xl px-3 py-2 text-sm bg-white">
</select>
<input type="tel" id="new-st-phone" placeholder="Telefono Genitore" class="border border-slate-300 rounded-xl px-3 py-2 text-sm" />
</div>
<button onclick="addStudent()" class="w-full bg-slate-900 hover:bg-slate-800 text-white font-semibold py-2.5 rounded-xl text-sm"> + Registra Alunno in Archivio </button>
</div>
<!-- Nuova Fermata -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-3">
<div class="flex items-center justify-between gap-2">
<h3 class="font-bold text-slate-900">Aggiungi Fermata Scuolabus</h3>
<span class="text-[11px] font-semibold bg-emerald-50 text-emerald-800 px-2 py-0.5 rounded-full">📍 Ricerca GPS da Via</span>
</div>
<div class="flex gap-2">
<input type="text" id="new-stop-name" onkeydown="if(event.key==='Enter'){event.preventDefault();lookupStopCoordsByStreet();}" placeholder="Scrivi la via o piazza (es. Via Roma, Piazza Vittorio Emanuele)" class="flex-1 border border-slate-300 rounded-xl px-3 py-2 text-sm focus:outline-none focus:ring-2 focus:ring-emerald-400" />
<button type="button" id="btn-geocode-stop" onclick="lookupStopCoordsByStreet()" class="bg-slate-900 hover:bg-slate-800 text-white font-semibold px-3.5 py-2 rounded-xl text-xs whitespace-nowrap transition"> 🔍 Cerca Via </button>
</div>
<div id="geocode-results-box" class="hidden bg-slate-50 border border-slate-200 rounded-xl p-2.5 space-y-1.5 text-xs">
</div>
<div id="geocode-feedback" class="hidden text-xs font-medium rounded-lg px-2.5 py-1.5">
</div>
<div class="grid grid-cols-1 sm:grid-cols-3 gap-3">
<input type="number" step="0.000001" id="new-stop-lat" placeholder="Latitudine (auto)" class="border border-slate-300 rounded-xl px-3 py-2 text-sm bg-slate-50" />
<input type="number" step="0.000001" id="new-stop-lng" placeholder="Longitudine (auto)" class="border border-slate-300 rounded-xl px-3 py-2 text-sm bg-slate-50" />
<input type="time" id="new-stop-time" value="07:45" class="border border-slate-300 rounded-xl px-3 py-2 text-sm" />
</div>
<button onclick="addStop()" class="w-full bg-emerald-600 hover:bg-emerald-700 text-white font-semibold py-2.5 rounded-xl text-sm"> + Aggiungi Fermata al Percorso </button>
</div>
</div>
<!-- Archivio Alunni & Stampa Tessere QR -->
<div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm">
<div class="flex items-center justify-between mb-4">
<h3 class="font-bold text-slate-900">Archivio Alunni & Tessere QR</h3>
<button onclick="window.print()" class="bg-slate-100 hover:bg-slate-200 text-slate-800 font-semibold px-3 py-1.5 rounded-lg text-xs"> 🖨️ Stampa Tessere QR </button>
</div>
<div id="print-area" class="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-3 gap-4">
</div>
</div>
</div>
</section>
</main>
<script> /* ========================================================================== CONFIGURAZIONE FIREBASE FIRESTORE ========================================================================== */ const FIREBASE_CONFIG = {
  apiKey: "AIzaSyChTCbZ79nWf_zN3W_P_BaFE-eU7DCgVLs",
  authDomain: "scuolabus-marano-equo.firebaseapp.com",
  databaseURL: "https://scuolabus-marano-equo-default-rtdb.europe-west1.firebasedatabase.app",
  projectId: "scuolabus-marano-equo",
  storageBucket: "scuolabus-marano-equo.firebasestorage.app",
  messagingSenderId: "1015694353008",
  appId: "1:1015694353008:web:f170be9eb113f4b9554ab5"
}; let db = null; let auth = null; let firebaseReady = false; let currentAuthUser = null; let listenersStarted = false; function setAuthFeedback(msg, isError = false) { const el = document.getElementById("auth-feedback"); if (!el) return; el.textContent = msg; el.className = isError ? "text-xs font-semibold rounded-xl p-3 bg-rose-50 text-rose-700 border border-rose-200" : "text-xs font-semibold rounded-xl p-3 bg-emerald-50 text-emerald-700 border border-emerald-200"; el.classList.remove("hidden"); } function updateAuthUI(user) { currentAuthUser = user || null; const pillLabel = document.getElementById("auth-pill-label"); const sessionBox = document.getElementById("auth-session-box"); const emailEl = document.getElementById("auth-current-email"); if (pillLabel) { pillLabel.textContent = user ? (user.email || "Autenticato") : "Accedi"; } if (sessionBox && emailEl) { if (user) { sessionBox.classList.remove("hidden"); emailEl.textContent = user.email || user.uid; state.comuneUnlocked = true; document.getElementById("comune-lock")?.classList.add("hidden"); document.getElementById("comune-panel")?.classList.remove("hidden"); renderComuneViews(); } else { sessionBox.classList.add("hidden"); emailEl.textContent = "-"; } } } async function loginFirebaseUser(event) { event.preventDefault(); if (!firebaseReady || !auth) { setAuthFeedback("Configura prima le credenziali Firebase in FIREBASE_CONFIG.", true); return; } const email = document.getElementById("auth-email")?.value.trim() || ""; const password = document.getElementById("auth-password")?.value || ""; const btn = document.getElementById("btn-auth-submit"); if (!email || !password) return; if (btn) btn.disabled = true; try { const cred = await auth.signInWithEmailAndPassword(email, password); updateAuthUI(cred.user); setAuthFeedback(`Accesso effettuato come ${cred.user.email}.`, false); } catch (err) { console.error("Errore login Firebase Auth:", err); setAuthFeedback(err?.message || "Credenziali non valide o accesso non abilitato.", true); } finally { if (btn) btn.disabled = false; } } async function logoutFirebaseUser() { if (!firebaseReady || !auth) return; try { await auth.signOut(); updateAuthUI(null); setAuthFeedback("Sessione chiusa.", false); } catch (err) { console.error("Errore logout:", err); } } const FB_CUSTOM_CFG_KEY = "scuolabus_marano_equo_fb_cfg_v1"; function getEffectiveFirebaseConfig() { try { const raw = localStorage.getItem(FB_CUSTOM_CFG_KEY); if (raw) { const parsed = JSON.parse(raw); if (parsed && parsed.apiKey && parsed.projectId) { return { apiKey: parsed.apiKey.trim(), authDomain: (parsed.authDomain || `${parsed.projectId}.firebaseapp.com`).trim(), databaseURL: (parsed.databaseURL || `https://${parsed.projectId}-default-rtdb.europe-west1.firebasedatabase.app`).trim(), projectId: parsed.projectId.trim(), storageBucket: (parsed.storageBucket || `${parsed.projectId}.firebasestorage.app`).trim(), messagingSenderId: (parsed.messagingSenderId || "").trim(), appId: (parsed.appId || "").trim() }; } } } catch (_) {} return FIREBASE_CONFIG; } function populateFirebaseConfigInputs() { const cfg = getEffectiveFirebaseConfig(); const setVal = (id, val) => { const el = document.getElementById(id); if (el && val && !String(val).startsWith("INSERISCI_")) el.value = val; }; setVal("fb-cfg-apiKey", cfg.apiKey); setVal("fb-cfg-projectId", cfg.projectId); setVal("fb-cfg-authDomain", cfg.authDomain); setVal("fb-cfg-appId", cfg.appId);
setVal("fb-cfg-databaseURL", cfg.databaseURL); } function parsePastedFirebaseConfig(rawText) { if (!rawText || !rawText.trim()) return {}; const out = {}; const keys = ["apiKey", "authDomain", "databaseURL", "projectId", "storageBucket", "messagingSenderId", "appId"]; keys.forEach((k) => { const re = new RegExp(`${k}\\s*[:=]\\s*["']([^"']+)["']`, "i"); const m = re.exec(rawText); if (m && m[1]) out[k] = m[1].trim(); }); return out; } function saveAndConnectFirebaseConfig() { const pasted = parsePastedFirebaseConfig(document.getElementById("fb-json-paste")?.value || ""); const apiKey = (document.getElementById("fb-cfg-apiKey")?.value || pasted.apiKey || "").trim(); const projectId = (document.getElementById("fb-cfg-projectId")?.value || pasted.projectId || "").trim(); const authDomain = ( document.getElementById("fb-cfg-authDomain")?.value || pasted.authDomain || (projectId ? `${projectId}.firebaseapp.com` : "") ).trim(); const appId = (document.getElementById("fb-cfg-appId")?.value || pasted.appId || "").trim(); const databaseURL = (document.getElementById("fb-cfg-databaseURL")?.value || pasted.databaseURL || `https://${projectId}-default-rtdb.europe-west1.firebasedatabase.app`).trim(); if (!apiKey || !projectId) { setAuthFeedback("Inserisci almeno apiKey e projectId del tuo progetto Firebase.", true); return; } const merged = { apiKey, authDomain, databaseURL, projectId, storageBucket: pasted.storageBucket || `${projectId}.firebasestorage.app`, messagingSenderId: pasted.messagingSenderId || "", appId }; try { localStorage.setItem(FB_CUSTOM_CFG_KEY, JSON.stringify(merged)); } catch (_) {} Object.assign(FIREBASE_CONFIG, merged); initFirebase(true); setAuthFeedback(`Configurazione Firebase salvata per il progetto "${projectId}".`, false); } 

function copyOpenFirestoreRules() {
  const codeEl = document.getElementById("fb-open-rules-code");
  const fbEl = document.getElementById("fb-copy-feedback");
  const rulesText = codeEl ? codeEl.textContent : "";
  if (!rulesText) return;
  const showCopied = () => {
    if (!fbEl) return;
    fbEl.textContent = "Regole copiate! Incollale in Firebase Console → Firestore Database → Regole e clicca Pubblica.";
    fbEl.classList.remove("hidden");
  };
  if (navigator.clipboard && navigator.clipboard.writeText) {
    navigator.clipboard.writeText(rulesText).then(showCopied).catch(() => {
      const ta = document.createElement("textarea");
      ta.value = rulesText;
      document.body.appendChild(ta);
      ta.select();
      document.execCommand("copy");
      document.body.removeChild(ta);
      showCopied();
    });
  } else {
    const ta = document.createElement("textarea");
    ta.value = rulesText;
    document.body.appendChild(ta);
    ta.select();
    document.execCommand("copy");
    document.body.removeChild(ta);
    showCopied();
  }
}

async function testFirebaseConnectionNow() {
  const diag = document.getElementById("fb-diag-box");
  if (diag) {
    diag.classList.remove("hidden");
    diag.textContent = "Verifica connessione Firebase in corso...";
  }
  const cfg = getEffectiveFirebaseConfig();
  const lines = [
    `Protocollo: ${window.location.protocol}`,
    `ProjectId: ${cfg.projectId || "-"}`,
    `Firebase SDK caricato: ${typeof firebase !== "undefined"}`,
    `App inizializzate: ${typeof firebase !== "undefined" ? firebase.apps.length : 0}`
  ];
  try {
    if (!firebaseReady || !db) {
      initFirebase(true);
    }
    if (!db) {
      lines.push("Risultato: Firestore non inizializzato.");
    } else {
      try {
        const snap = await db.collection("config").doc("corsa").get();
        lines.push(`Lettura Firestore config/corsa: OK (esiste=${snap.exists})`);
        setDbStatusUI("ok", `Connesso (${cfg.projectId})`);
      } catch (fsErr) {
        lines.push(`Errore Firestore: ${fsErr?.code || "errore"} - ${fsErr?.message || fsErr}`);
        if (fsErr?.code === "permission-denied") {
          lines.push("Azione richiesta: copia le regole qui sotto, incollale su Firebase Console -> Firestore Database -> Regole e premi Pubblica.");
          document.getElementById("fb-rules-helper")?.classList.remove("hidden");
        }
        if (rtdb) {
          try {
            const rtSnap = await rtdb.ref("abbinamenti_figli").limitToFirst(1).once("value");
            lines.push(`Lettura Realtime Database (abbinamenti_figli): OK (esiste=${rtSnap.exists()})`);
            setDbStatusUI("ok", `RTDB Connesso (${cfg.projectId})`);
          } catch (rtErr) {
            lines.push(`Errore Realtime Database: ${rtErr?.code || "errore"} - ${rtErr?.message || rtErr}`);
            setDbStatusUI("warn", "DB bloccato / Locale");
          }
        } else {
          setDbStatusUI("warn", "Firestore bloccato / Locale");
        }
      }
    }
  } catch (err) {
    lines.push(`Errore Firestore: ${err?.code || "errore"} - ${err?.message || err}`);
    if (err?.code === "permission-denied") {
      lines.push("Azione richiesta: copia le regole qui sotto, incollale su Firebase Console -> Firestore Database -> Regole e premi Pubblica.");
      document.getElementById("fb-rules-helper")?.classList.remove("hidden");
    }
    setDbStatusUI("warn", "Firestore bloccato / Locale");
  }
  if (diag) diag.textContent = lines.join("\n");
}

function clearSavedFirebaseConfig() { try { localStorage.removeItem(FB_CUSTOM_CFG_KEY); } catch (_) {} setAuthFeedback("Configurazione Firebase salvata nel browser rimossa.", false); } function setDbStatusUI(statusType, message) {
  const dot = document.getElementById("db-dot");
  const text = document.getElementById("db-text");
  if (!dot || !text) return;
  if (statusType === "ok") {
    dot.className = "w-2.5 h-2.5 rounded-full bg-emerald-400";
  } else if (statusType === "warn") {
    dot.className = "w-2.5 h-2.5 rounded-full bg-amber-400";
  } else {
    dot.className = "w-2.5 h-2.5 rounded-full bg-amber-400";
  }
  text.textContent = message;
}

function initFirebase(isReinit = false) {
  const badge = document.getElementById("fb-saved-badge");
  const cfg = getEffectiveFirebaseConfig();
  if (
    typeof firebase === "undefined" ||
    !cfg.apiKey ||
    !cfg.projectId
  ) {
    setDbStatusUI("warn", "Firebase in attesa / non connesso");
    if (badge) badge.textContent = "Non connesso";
    firebaseReady = false;
    return;
  }
  try {
    if (!firebase.apps.length) {
      firebase.initializeApp(cfg);
    } else if (isReinit) {
      const appInstance = firebase.app();
      appInstance.options.apiKey = cfg.apiKey;
      appInstance.options.projectId = cfg.projectId;
      appInstance.options.authDomain = cfg.authDomain;
      if (cfg.appId) appInstance.options.appId = cfg.appId;
      if (cfg.databaseURL) appInstance.options.databaseURL = cfg.databaseURL;
    }
    db = firebase.firestore();
    auth = firebase.auth();
    firebaseReady = true;
    setDbStatusUI("ok", `Firebase (${cfg.projectId})`);
    if (badge) badge.textContent = cfg.projectId;

    // Avvia i listener una sola volta e semina i dati solo se necessario
    startFirestoreListeners();
    initRealtimeDatabaseSync();
    startAdminPinListeners(); startDriverPinListeners();
    if (!isReinit) {
      seedFirestoreIfEmpty();
    }

    auth.onAuthStateChanged(async (user) => {
      updateAuthUI(user);
      if (user) {
        setDbStatusUI("ok", `Connesso (${cfg.projectId})`);
        await seedFirestoreIfEmpty();
        startFirestoreListeners();
      }
    });
  } catch (err) {
    console.warn("Firebase non disponibile, continuo in modalità locale:", err);
    firebaseReady = false;
    db = null;
    setDbStatusUI("warn", "Firebase non connesso");
    if (badge) badge.textContent = "Non connesso";
  }
} initFirebase(false);


let fbKeepAliveInterval = null;
let fbReconnectInFlight = false;

let rtdbConnectedListenerAttached = false;

function attachRtdbConnectionWatcher() {
  if (!rtdb || rtdbConnectedListenerAttached) return;
  rtdbConnectedListenerAttached = true;
  try {
    rtdb.ref(".info/connected").on("value", (snap) => {
      const connected = Boolean(snap.val());
      if (connected && firebaseReady) {
        setDbStatusUI("ok", `Firebase (${getEffectiveFirebaseConfig().projectId})`);
      } else if (!connected && navigator.onLine !== false && firebaseReady) {
        try {
          rtdb.goOnline();
        } catch (_) {}
      }
    }, () => {});
  } catch (_) {}
}

async function ensureFirebaseAlive(forceReconnect = false) {
  if (fbReconnectInFlight) return;
  fbReconnectInFlight = true;
  try {
    if (!firebaseReady || !db || (typeof firebase !== "undefined" && !firebase.apps.length)) {
      initFirebase(true);
    }
    if (!rtdb && firebaseReady) {
      initRealtimeDatabaseSync();
    }
    attachRtdbConnectionWatcher();

    if (firebaseReady && db) {
      try {
        await db.enableNetwork();
      } catch (_) {}
      if (!listenersStarted) {
        startFirestoreListeners();
      }
      try {
        const snap = await db.collection("config").doc("corsa").get({ source: "server" }).catch(() => db.collection("config").doc("corsa").get());
        if (snap && snap.exists) {
          const d = snap.data() || {};
          if (d.corsaAttiva) state.corsa = d.corsaAttiva;
          if (d.statoCorsa || d.corsaStato) state.corsaStato = d.statoCorsa || d.corsaStato;
          if (d.terminataAt !== undefined) state.corsaTerminataAt = d.terminataAt || null;
          saveLocalFallback();
          renderCorsaBanner();
        }
        setDbStatusUI("ok", `Firebase (${getEffectiveFirebaseConfig().projectId})`);
      } catch (err) {
        if (err && err.code === "permission-denied") {
          handleFirestoreError(err, "keepAlive");
        } else if (forceReconnect) {
          stopAllFirebaseListeners();
          if (rtdb) {
            try { rtdb.ref(".info/connected").off(); } catch (_) {}
          }
          rtdbConnectedListenerAttached = false;
          initFirebase(true);
        }
      }
    }
    if (rtdb) {
      try {
        rtdb.goOnline();
        if (!rtdbListenersStarted) {
          startRealtimeDatabaseListeners();
        }
      } catch (_) {}
    }
  } finally {
    fbReconnectInFlight = false;
  }
}

function startFirebaseKeepAlive() {
  if (fbKeepAliveInterval) clearInterval(fbKeepAliveInterval);
  fbKeepAliveInterval = setInterval(() => {
    if (navigator.onLine !== false) {
      ensureFirebaseAlive(false);
    }
  }, 15000);

  document.addEventListener("visibilitychange", () => {
    if (!document.hidden && navigator.onLine !== false) {
      ensureFirebaseAlive(true);
    }
  });

  window.addEventListener("online", () => {
    ensureFirebaseAlive(true);
  });

  window.addEventListener("focus", () => {
    if (navigator.onLine !== false) {
      ensureFirebaseAlive(false);
    }
  });
}

async function enableFirebaseNow() {
  initFirebase(true);
  if (!firebaseReady || !db) {
  initFirebase(true);
}
if (firebaseReady && db) {
    // Modalità solo Firebase: nessuna persistenza locale su disco}
    await seedFirestoreIfEmpty();
    startFirestoreListeners();
    await testFirebaseConnectionNow();
  }
}
 /* ========================================================================== STATO APPLICAZIONE & DATI INIZIALI ========================================================================== */ const LOCAL_STORAGE_KEY = "scuolabus_marano_equo_v1"; let COMUNE_PIN = "8492"; const ADMIN_PIN_STORAGE_KEY = "scuolabus_marano_equo_admin_pin_v1"; const DEFAULT_STOPS = [ { id: "stop-1", name: "Piazza Vittorio Emanuele", lat: 41.9942, lng: 13.0165, time: "07:35" }, { id: "stop-2", name: "Via Roma / Bivio", lat: 41.9958, lng: 13.0148, time: "07:42" }, { id: "stop-3", name: "Località Colle / Fontana", lat: 41.9974, lng: 13.0192, time: "07:50" }, { id: "stop-4", name: "Plesso Scolastico Marano Equo", lat: 41.9931, lng: 13.0184, time: "08:00" } ]; function generateRandomUniqueQrCode(existingCodes = []) {
  const used = new Set(
    (Array.isArray(existingCodes) ? existingCodes : [])
      .map((c) => String(c || "").trim().toUpperCase())
      .filter(Boolean)
  );
  const alphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  const randChunk = (len) => {
    let out = "";
    if (typeof crypto !== "undefined" && typeof crypto.getRandomValues === "function") {
      const arr = new Uint32Array(len);
      crypto.getRandomValues(arr);
      for (let i = 0; i < len; i++) {
        out += alphabet[arr[i] % alphabet.length];
      }
      return out;
    }
    for (let i = 0; i < len; i++) {
      out += alphabet[Math.floor(Math.random() * alphabet.length)];
    }
    return out;
  };
  let candidate = "";
  let attempts = 0;
  do {
    candidate = `${randChunk(4)}-${randChunk(4)}`;
    attempts += 1;
  } while (used.has(candidate) && attempts < 1000);
  if (used.has(candidate)) {
    candidate = `${Date.now().toString(36).toUpperCase()}-${randChunk(4)}`;
  }
  return candidate;
}

function ensureRandomQrCodesForAllStudents(forceNew = false) {
  const assigned = new Set();
  state.students.forEach((st) => {
    if (!forceNew && st.qrPayload && !assigned.has(String(st.qrPayload).trim().toUpperCase())) {
      st.qrPayload = String(st.qrPayload).trim().toUpperCase();
      assigned.add(st.qrPayload);
    } else {
      const nextCode = generateRandomUniqueQrCode([...assigned, st.code]);
      st.qrPayload = nextCode;
      assigned.add(nextCode);
    }
  });
}

function getStudentQrPayload(student) {
  if (!student) return "";
  const used = state.students
    .filter((s) => s !== student && s.qrPayload)
    .map((s) => String(s.qrPayload).trim().toUpperCase());
  if (!student.qrPayload || used.includes(String(student.qrPayload).trim().toUpperCase())) {
    student.qrPayload = generateRandomUniqueQrCode([...used, student.code]);
  } else {
    student.qrPayload = String(student.qrPayload).trim().toUpperCase();
  }
  return student.qrPayload;
}

function generateRandomParentPin() {
  if (typeof crypto !== "undefined" && typeof crypto.getRandomValues === "function") {
    const arr = new Uint32Array(1);
    crypto.getRandomValues(arr);
    return String(100000 + (arr[0] % 900000));
  }
  return String(Math.floor(100000 + Math.random() * 900000));
}

function ensureParentPinsForAllStudents(forceNew = false) {
  state.students.forEach((st) => {
    const cleanPin = String(st.parentPin || "").trim();
    if (forceNew || !/^\d{4,8}$/.test(cleanPin)) {
      st.parentPin = generateRandomParentPin();
    } else {
      st.parentPin = cleanPin;
    }
  });
}

function getStudentParentPin(student) {
  if (!student) return "";
  const cleanPin = String(student.parentPin || "").trim();
  if (!/^\d{4,8}$/.test(cleanPin)) {
    student.parentPin = generateRandomParentPin();
  } else {
    student.parentPin = cleanPin;
  }
  return student.parentPin;
}


const DEFAULT_STUDENTS = [
  { id: "ME-001", code: "ME-001", qrPayload: "", parentPin: "", name: "Giulia Rossi", school: "Scuola Primaria Marano Equo", defaultStopId: "stop-1", phone: "3331112233", status: "in_attesa", lastUpdate: "-", altStopId: null, altNote: "" },
  { id: "ME-002", code: "ME-002", qrPayload: "", parentPin: "", name: "Lorenzo Bianchi", school: "Scuola Primaria Marano Equo", defaultStopId: "stop-2", phone: "3332223344", status: "in_attesa", lastUpdate: "-", altStopId: null, altNote: "" },
  { id: "ME-003", code: "ME-003", qrPayload: "", parentPin: "", name: "Sofia Conti", school: "Scuola Secondaria I Grado", defaultStopId: "stop-3", phone: "3333334455", status: "in_attesa", lastUpdate: "-", altStopId: null, altNote: "" },
  { id: "ME-004", code: "ME-004", qrPayload: "", parentPin: "", name: "Matteo Ferri", school: "Scuola Primaria Marano Equo", defaultStopId: "stop-1", phone: "3334445566", status: "in_attesa", lastUpdate: "-", altStopId: null, altNote: "" }
]; const state = { role: "genitori", corsa: "andata", corsaStato: "in_corso", corsaTerminataAt: null, bus: { lat: 41.9942, lng: 13.0165, mode: "off", updatedAt: null }, stops: [...DEFAULT_STOPS], students: [...DEFAULT_STUDENTS], selectedStudentCode: null, autistaUnlocked: false, comuneUnlocked: false }; let parentMap = null; let busMarker = null; let stopsLayerGroup = null; let routePolyline = null; let studentStopMarker = null; let html5QrScanner = null; let scannerActive = false; let realGpsWatchId = null; let simIntervalId = null; let simRouteIndex = 0; /* -------------------- UTILITY -------------------- */ function nowTime() { return new Date().toLocaleTimeString("it-IT", { hour: "2-digit", minute: "2-digit", second: "2-digit" }); } function getStopById(stopId) { return state.stops.find((s) => s.id === stopId) || null; } function getStudentByCode(code) {
  if (!code) return null;
  const clean = code.trim().toUpperCase();
  return state.students.find((s) => {
    const c = String(s.code || "").toUpperCase();
    const q = String(s.qrPayload || "").toUpperCase();
    return c === clean || (q && q === clean);
  }) || null;
} function haversineKm(lat1, lon1, lat2, lon2) { const R = 6371; const toRad = (v) => (v * Math.PI) / 180; const dLat = toRad(lat2 - lat1); const dLon = toRad(lon2 - lon1); const a = Math.sin(dLat / 2) * Math.sin(dLat / 2) + Math.cos(toRad(lat1)) * Math.cos(toRad(lat2)) * Math.sin(dLon / 2) * Math.sin(dLon / 2); return R * 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1 - a)); } const RUN_MEMORY_STORAGE_KEY = "scuolabus_marano_equo_run_memory_v1";

function buildRunMemoryPayload() {
  return {
    savedAt: new Date().toISOString(),
    dayKey: new Date().toISOString().slice(0, 10),
    corsa: state.corsa,
    corsaStato: state.corsaStato,
    corsaTerminataAt: state.corsaTerminataAt,
    bus: state.bus,
    stops: state.stops,
    students: state.students.map((st) => ({
      code: st.code,
      status: st.status,
      altStopId: st.altStopId || null,
      altNote: st.altNote || "",
      lastUpdate: st.lastUpdate || "-",
      qrPayload: st.qrPayload || "",
      parentPin: st.parentPin || ""
    }))
  };
}

function saveLocalFallback() {
  try {
    if (state.corsaStato === "terminata") {
      localStorage.removeItem(RUN_MEMORY_STORAGE_KEY);
      return;
    }
    localStorage.setItem(RUN_MEMORY_STORAGE_KEY, JSON.stringify(buildRunMemoryPayload()));
  } catch (_) {}
}

function loadLocalFallback() {
  try {
    const raw = localStorage.getItem(RUN_MEMORY_STORAGE_KEY);
    if (!raw) return;
    const saved = JSON.parse(raw);
    if (!saved || typeof saved !== "object") return;
    const todayKey = new Date().toISOString().slice(0, 10);
    if (saved.dayKey && saved.dayKey !== todayKey) {
      localStorage.removeItem(RUN_MEMORY_STORAGE_KEY);
      return;
    }
    if (saved.corsaStato === "terminata") {
      localStorage.removeItem(RUN_MEMORY_STORAGE_KEY);
      return;
    }
    if (saved.corsa) state.corsa = saved.corsa;
    if (saved.corsaStato) state.corsaStato = saved.corsaStato;
    if (saved.corsaTerminataAt !== undefined) state.corsaTerminataAt = saved.corsaTerminataAt || null;
    if (saved.bus && typeof saved.bus === "object") {
      state.bus = {
        lat: Number(saved.bus.lat ?? state.bus.lat),
        lng: Number(saved.bus.lng ?? state.bus.lng),
        mode: saved.bus.mode || state.bus.mode || "off",
        updatedAt: saved.bus.updatedAt || state.bus.updatedAt || null
      };
    }
    if (Array.isArray(saved.stops) && saved.stops.length) {
      state.stops = saved.stops;
    }
    if (Array.isArray(saved.students) && saved.students.length) {
      const byCode = new Map(saved.students.map((s) => [String(s.code || "").toUpperCase(), s]));
      state.students = state.students.map((st) => {
        const hit = byCode.get(String(st.code || "").toUpperCase());
        if (!hit) return st;
        return {
          ...st,
          status: hit.status || st.status || "in_attesa",
          altStopId: hit.altStopId !== undefined ? hit.altStopId : st.altStopId,
          altNote: hit.altNote !== undefined ? hit.altNote : st.altNote,
          lastUpdate: hit.lastUpdate || st.lastUpdate || "-",
          qrPayload: hit.qrPayload || st.qrPayload || "",
          parentPin: hit.parentPin || st.parentPin || ""
        };
      });
    }
  } catch (_) {}
} /* -------------------- INIZIALIZZAZIONE & FIRESTORE -------------------- */ document.addEventListener("DOMContentLoaded", async () => { loadLocalFallback(); loadAdminPinLocal(); loadDriverPinLocal(); ensureRandomQrCodesForAllStudents(false); ensureParentPinsForAllStudents(false); saveLocalFallback(); populateFirebaseConfigInputs(); renderAll(); switchRole("genitori");

setTimeout(() => {
  const txt = document.getElementById("db-text");
  if (txt && txt.textContent.trim().toLowerCase().startsWith("connessione")) {
    if (firebaseReady && db) {
      setDbStatusUI("ok", `Connesso (${getEffectiveFirebaseConfig().projectId})`);
    } else {
      setDbStatusUI("warn", "Firebase in attesa / non connesso");
    }
  }
}, 2000);
 if (!firebaseReady) {
  initFirebase(true);
}
if (firebaseReady && db) {
    // Modalità solo Firebase: nessuna persistenza locale su disco
  await seedFirestoreIfEmpty();
  startFirestoreListeners();
  initRealtimeDatabaseSync();
  startFirebaseKeepAlive();
  window.addEventListener("pagehide", () => saveLocalFallback());
  window.addEventListener("beforeunload", () => saveLocalFallback());
} }); function handleFirestoreError(err, contextLabel) {
  console.warn(`Avviso Firestore (${contextLabel}):`, err);
  if (!err) return;
  if (err.code === "permission-denied") {
    setDbStatusUI("warn", "Firestore: Permessi negati (Firebase non autorizzato)");
  } else if (err.code === "unavailable" || err.code === "failed-precondition") {
    setDbStatusUI("warn", "Firestore non raggiungibile (Firebase non autorizzato)");
  }
} async function seedFirestoreIfEmpty() {
  if (!firebaseReady || !db) return;
  try {
    ensureRandomQrCodesForAllStudents(false);
    ensureParentPinsForAllStudents(false);

    const corsaDoc = await db.collection("config").doc("corsa").get();
    if (!corsaDoc.exists) {
      await db.collection("config").doc("corsa").set({ corsaAttiva: state.corsa, updatedAt: new Date().toISOString() }, { merge: true });
    }
    const busDoc = await db.collection("bus").doc("live").get();
    if (!busDoc.exists) {
      await db.collection("bus").doc("live").set({ lat: state.bus.lat, lng: state.bus.lng, mode: state.bus.mode, updatedAt: new Date().toISOString() }, { merge: true });
    }
    const stopsSnap = await db.collection("fermate").limit(1).get();
    if (stopsSnap.empty) {
      const batch = db.batch();
      state.stops.forEach((stop) => {
        const ref = db.collection("fermate").doc(stop.id);
        batch.set(ref, { name: stop.name, lat: stop.lat, lng: stop.lng, time: stop.time }, { merge: true });
      });
      await batch.commit();
    }
    const studentsSnap = await db.collection("alunni").limit(1).get();
    if (studentsSnap.empty) {
      const batch = db.batch();
      state.students.forEach((st) => {
        const ref = db.collection("alunni").doc(st.code);
        batch.set(ref, st, { merge: true });
      });
      await batch.commit();
    } else {
      // Sincronizza eventuali qrPayload o parentPin mancanti su Firestore
      const batch = db.batch();
      let hasPatch = false;
      studentsSnap.forEach((doc) => {
        const d = doc.data() || {};
        const match = state.students.find((s) => s.code === (d.code || doc.id));
        if (match) {
          const patch = {};
          if (!d.qrPayload && match.qrPayload) {
            patch.qrPayload = match.qrPayload;
            hasPatch = true;
          }
          if (!d.parentPin && match.parentPin) {
            patch.parentPin = match.parentPin;
            hasPatch = true;
          }
          if (hasPatch) {
            batch.set(doc.ref, patch, { merge: true });
          }
        }
      });
      if (hasPatch) {
        await batch.commit();
      }
    }
    setDbStatusUI("ok", `Firebase (${getEffectiveFirebaseConfig().projectId})`);
  } catch (err) {
    handleFirestoreError(err, "seed iniziale");
  }
} 
let rtdb = null;
let rtdbListenersStarted = false;

function initRealtimeDatabaseSync() {
  if (!firebaseReady || typeof firebase.database !== "function") return;
  try {
    const cfg = getEffectiveFirebaseConfig();
    const dbUrl = cfg.databaseURL || `https://${cfg.projectId}-default-rtdb.europe-west1.firebasedatabase.app`;
    rtdb = firebase.database(dbUrl);
    startRealtimeDatabaseListeners();
  } catch (err) {
    console.warn("Realtime Database non inizializzato:", err);
  }
}

function startRealtimeDatabaseListeners() {
  if (!rtdb || rtdbListenersStarted) return;
  rtdbListenersStarted = true;

  rtdb.ref("scuolabus/corsa").on("value", (snap) => {
    const val = snap.val();
    if (!val) return;
    const nextCorsa = typeof val === "string" ? val : (val.corsaAttiva || state.corsa);
    const nextStato = typeof val === "object" && val !== null ? (val.statoCorsa || val.corsaStato || state.corsaStato) : state.corsaStato;
    const nextEndedAt = typeof val === "object" && val !== null ? (val.terminataAt || null) : state.corsaTerminataAt;
    if (nextCorsa !== state.corsa || nextStato !== state.corsaStato || nextEndedAt !== state.corsaTerminataAt) {
      state.corsa = nextCorsa;
      state.corsaStato = nextStato || "in_corso";
      state.corsaTerminataAt = nextEndedAt;
      saveLocalFallback();
      renderCorsaBanner();
      renderDriverViews();
      renderParentDashboard();
    }
  }, () => {});

  rtdb.ref("scuolabus/busLive").on("value", (snap) => {
    const d = snap.val();
    if (!d) return;
    if (simIntervalId || realGpsWatchId !== null) return;
    state.bus = {
      lat: Number(d.lat ?? state.bus.lat ?? 41.9942),
      lng: Number(d.lng ?? state.bus.lng ?? 13.0165),
      mode: d.mode || state.bus.mode || "off",
      updatedAt: d.updatedAt || null
    };
    saveLocalFallback();
    renderDriverGpsStatus();
    updateMapAndETA();
  }, () => {});

  rtdb.ref("scuolabus/fermate").on("value", (snap) => {
    const val = snap.val();
    if (!val) return;
    const arr = Array.isArray(val) ? val.filter(Boolean) : Object.entries(val).map(([k, v]) => ({ id: k, ...(v || {}) }));
    if (arr.length) {
      state.stops = arr.sort((a, b) => String(a.time || "").localeCompare(String(b.time || "")));
      saveLocalFallback();
      renderStopSelects();
      renderParentDashboard();
      renderDriverViews();
      renderComuneViews();
      updateMapAndETA();
    }
  }, () => {});

  rtdb.ref("scuolabus/alunni").on("value", (snap) => {
    const val = snap.val();
    if (!val) return;
    const arr = Array.isArray(val) ? val.filter(Boolean) : Object.entries(val).map(([k, v]) => ({ id: k, code: k, ...(v || {}) }));
    if (arr.length) {
      state.students = arr.sort((a, b) => String(a.code || "").localeCompare(String(b.code || "")));
      ensureRandomQrCodesForAllStudents(false);
      ensureParentPinsForAllStudents(false);
      saveLocalFallback();
      renderCorsaBanner();
      renderParentDropdown();
      renderParentDashboard();
      renderDriverViews();
      renderComuneViews();
    }
  }, () => {});
}

let firestoreUnsubs = [];

function stopAllFirebaseListeners() {
  firestoreUnsubs.forEach((unsub) => {
    try { if (typeof unsub === "function") unsub(); } catch (_) {}
  });
  firestoreUnsubs = [];
  listenersStarted = false;

  if (rtdb) {
    try {
      rtdb.ref("scuolabus/corsa").off();
      rtdb.ref("scuolabus/busLive").off();
      rtdb.ref("scuolabus/fermate").off();
      rtdb.ref("scuolabus/alunni").off();
    } catch (_) {}
  }
  rtdbListenersStarted = false;
}

function startFirestoreListeners() {
  if (listenersStarted) return;
  listenersStarted = true;

  const u1 = db.collection("config")
    .doc("corsa")
    .onSnapshot(
      (doc) => {
        if (!doc.exists) return;
        const d = doc.data() || {};
        state.corsa = d.corsaAttiva || "andata";
        state.corsaStato = d.statoCorsa || d.corsaStato || "in_corso";
        state.corsaTerminataAt = d.terminataAt || null;
        saveLocalFallback();
        renderCorsaBanner();
        renderDriverViews();
        renderParentDashboard();
      },
      (err) => handleFirestoreError(err, "config/corsa")
    );

  const u2 = db.collection("bus")
    .doc("live")
    .onSnapshot(
      (doc) => {
        if (!doc.exists) return;
        if (simIntervalId || realGpsWatchId !== null) return;
        const d = doc.data();
        state.bus = {
          lat: Number(d.lat ?? 41.9942),
          lng: Number(d.lng ?? 13.0165),
          mode: d.mode || "off",
          updatedAt: d.updatedAt || null
        };
        saveLocalFallback();
        renderDriverGpsStatus();
        updateMapAndETA();
      },
      (err) => handleFirestoreError(err, "bus/live")
    );

  const u3 = db.collection("fermate")
    .orderBy("time")
    .onSnapshot(
      (snap) => {
        if (!snap.empty) {
          state.stops = snap.docs.map((doc) => ({ id: doc.id, ...doc.data() }));
        }
        saveLocalFallback();
        renderStopSelects();
        renderParentDashboard();
        renderDriverViews();
        renderComuneViews();
        updateMapAndETA();
      },
      (err) => handleFirestoreError(err, "fermate")
    );

  const u4 = db.collection("alunni")
    .orderBy("code")
    .onSnapshot(
      (snap) => {
        if (!snap.empty) {
          state.students = snap.docs.map((doc) => ({ id: doc.id, ...doc.data() }));
          ensureRandomQrCodesForAllStudents(false);
          ensureParentPinsForAllStudents(false);
        }
        saveLocalFallback();
        renderCorsaBanner();
        renderParentDropdown();
        renderParentDashboard();
        renderDriverViews();
        renderComuneViews();
      },
      (err) => {
        handleFirestoreError(err, "alunni");
        if (err && err.code === "permission-denied" && state.selectedStudentCode) {
          const uSub = db.collection("alunni").doc(state.selectedStudentCode).onSnapshot((doc) => {
            if (doc.exists) {
              const d = { id: doc.id, ...doc.data() };
              const idx = state.students.findIndex((s) => s.code === d.code);
              if (idx >= 0) state.students[idx] = d;
              else state.students.push(d);
              saveLocalFallback();
              renderParentDashboard();
              renderCorsaBanner();
            }
          }, () => {});
          firestoreUnsubs.push(uSub);
        }
      }
    );

  firestoreUnsubs.push(u1, u2, u3, u4);
} async function persistCorsa(corsaVal, statoVal = "in_corso", terminataAtVal = null) {
  state.corsa = corsaVal;
  state.corsaStato = statoVal || "in_corso";
  state.corsaTerminataAt = terminataAtVal;
  saveLocalFallback();
  renderCorsaBanner();
  renderDriverViews();
  renderParentDashboard();
  const payload = {
    corsaAttiva: corsaVal,
    statoCorsa: state.corsaStato,
    terminataAt: state.corsaTerminataAt,
    updatedAt: new Date().toISOString()
  };
  if (firebaseReady && db) {
    try {
      await db.collection("config").doc("corsa").set(payload, { merge: true });
    } catch (err) {
      handleFirestoreError(err, "persistCorsa");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/corsa").set(payload);
    } catch (_) {}
  }
}

async function terminaCorsaFirebase() {
  const corsaNome = state.corsa === "ritorno" ? "Ritorno – Pomeriggio" : "Andata – Mattina";
  if (!confirm(`Vuoi davvero TERMINARE la corsa "${corsaNome}" e sincronizzare la chiusura su Firebase?`)) {
    return;
  }
  stopRealGpsLoop();
  stopSimLoop();
  const endedAt = new Date().toISOString();
  await persistCorsa(state.corsa, "terminata", endedAt);
  try { localStorage.removeItem(RUN_MEMORY_STORAGE_KEY); } catch (_) {}
  await persistBusLocation(state.bus.lat, state.bus.lng, "off");
  if (firebaseReady && db) {
    try {
      await db.collection("corse_chiusure").add({
        corsa: state.corsa,
        corsaLabel: corsaNome,
        statoCorsa: "terminata",
        terminataAt: endedAt,
        alunniTotali: state.students.length,
        alunniRegistrati: state.students.filter((s) => s.status === "a_bordo" || s.status === "sceso").length
      });
    } catch (err) {
      handleFirestoreError(err, "terminaCorsaFirebase");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/ultimaCorsaTerminata").set({
        corsa: state.corsa,
        corsaLabel: corsaNome,
        terminataAt: endedAt
      });
    } catch (_) {}
  }
  alert(`Corsa "${corsaNome}" terminata e salvata su Firebase.`);
}

async function persistBusLocation(lat, lng, mode) {
  state.bus = { lat: Number(lat), lng: Number(lng), mode: mode || state.bus.mode || "off", updatedAt: new Date().toISOString() };
  saveLocalFallback();
  renderDriverGpsStatus();
  updateMapAndETA();
  if (!firebaseReady || !db) {
    try { initFirebase(true); } catch (_) {}
  }
  if (!rtdb && firebaseReady) {
    try { initRealtimeDatabaseSync(); } catch (_) {}
  }
  if (firebaseReady && db) {
    try {
      await db.collection("bus").doc("live").set(state.bus, { merge: true });
    } catch (err) {
      handleFirestoreError(err, "persistBusLocation");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/busLive").set(state.bus);
    } catch (_) {}
  }
}

async function persistStudentUpdate(code, patch) {
  const idx = state.students.findIndex((s) => s.code === code);
  if (idx === -1) return;
  state.students[idx] = { ...state.students[idx], ...patch, lastUpdate: patch.lastUpdate || nowTime() };
  saveLocalFallback();
  renderCorsaBanner();
  renderParentDropdown();
  renderParentDashboard();
  renderDriverViews();
  renderComuneViews();
  const fullStudent = state.students[idx];
  if (firebaseReady && db) {
    try {
      await db.collection("alunni").doc(code).set(
        { ...patch, lastUpdate: fullStudent.lastUpdate },
        { merge: true }
      );
    } catch (err) {
      handleFirestoreError(err, "persistStudentUpdate");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref(`scuolabus/alunni/${code}`).set(fullStudent);
    } catch (_) {}
  }
} /* -------------------- NAVIGAZIONE RUOLI -------------------- */ function switchRole(role) {
  try {
    const validRoles = ["genitori", "autista", "comune"];
    const targetRole = validRoles.includes(role) ? role : "genitori";
    state.role = targetRole;
    document.querySelectorAll('section[id^="view-"]').forEach((sec) => {
      const isMatch = sec.id === `view-${targetRole}`;
      sec.classList.toggle("hidden", !isMatch);
      sec.style.display = isMatch ? "" : "none";
    });
    validRoles.forEach((r) => {
      const view = document.getElementById(`view-${r}`);
      const tab = document.getElementById(`tab-${r}`);
      if (view) {
        const isMatch = r === targetRole;
        view.classList.toggle("hidden", !isMatch);
        view.style.display = isMatch ? "" : "none";
      }
      if (tab) {
        if (r === "auth") {
          tab.className = r === targetRole
            ? "role-tab text-xs bg-amber-400 text-slate-950 border border-amber-300 px-3 py-1.5 rounded-full font-bold transition"
            : "role-tab text-xs bg-slate-800 hover:bg-slate-700 text-slate-200 border border-slate-700 px-3 py-1.5 rounded-full font-semibold transition";
        } else if (r === targetRole) {
          tab.className = "role-tab px-4 py-2 rounded-lg text-sm font-semibold transition flex items-center gap-2 whitespace-nowrap bg-amber-400 text-slate-950";
        } else {
          tab.className = "role-tab px-4 py-2 rounded-lg text-sm font-semibold transition flex items-center gap-2 whitespace-nowrap text-slate-300 hover:bg-slate-700";
        }
      }
    });
    if (targetRole !== "autista" && scannerActive) {
      stopQRScanner();
    }
    if (targetRole === "autista") {
      renderDriverGpsStatus();
      renderDriverViews();
      // Avvio fotocamera su richiesta esplicita del pulsante
    }
    if (targetRole === "comune") {
      loadAdminPinLocal();
      if (state.comuneUnlocked) {
        document.getElementById("comune-lock")?.classList.add("hidden");
        document.getElementById("comune-panel")?.classList.remove("hidden");
      } else {
        document.getElementById("comune-lock")?.classList.remove("hidden");
        document.getElementById("comune-panel")?.classList.add("hidden");
      }
      renderStopSelects();
      renderComuneViews();
    }
    if (targetRole === "genitori" && state.selectedStudentCode) {
      setTimeout(() => { ensureParentMap(); updateMapAndETA(); }, 80);
    }
  } catch (err) {
    console.warn("Errore switchRole:", err);
  }
}

document.addEventListener("click", (e) => {
  const btn = e.target.closest("#tab-genitori, #tab-autista, #tab-comune, #tab-auth");
  if (!btn) return;
  const roleMap = {
    "tab-genitori": "genitori",
    "tab-autista": "autista",
    "tab-comune": "comune",
    
  };
  const role = roleMap[btn.id];
  if (role) {
    switchRole(role);
  }
}); function renderAll() { renderCorsaBanner(); renderParentDropdown(); renderStopSelects(); renderParentDashboard(); renderDriverGpsStatus(); renderDriverViews(); renderComuneViews(); } /* -------------------- BANNER CORSA ATTIVA -------------------- */ function renderCorsaBanner() {
  const iconEl = document.getElementById("corsa-icon");
  const labelEl = document.getElementById("corsa-label");
  const statusBadge = document.getElementById("corsa-status-badge");
  const btnEnd = document.getElementById("btn-termina-corsa");
  const btnDriverEnd = document.getElementById("btn-driver-end-corsa");
  const totEl = document.getElementById("stat-tot");
  const regEl = document.getElementById("stat-reg");
  const isRitorno = state.corsa === "ritorno";
  const isTerminata = state.corsaStato === "terminata";
  if (iconEl) iconEl.textContent = isRitorno ? "🌇" : "🌅";
  if (labelEl) labelEl.textContent = isRitorno ? "Ritorno – Pomeriggio" : "Andata – Mattina";
  if (statusBadge) {
    if (isTerminata) {
      statusBadge.textContent = "CORSA TERMINATA";
      statusBadge.className = "text-[11px] font-bold px-2.5 py-0.5 rounded-full bg-rose-100 text-rose-800";
    } else {
      statusBadge.textContent = "IN CORSO";
      statusBadge.className = "text-[11px] font-bold px-2.5 py-0.5 rounded-full bg-emerald-100 text-emerald-800";
    }
  }
  const btnComuneEnd = document.getElementById("btn-comune-end-corsa");
  if (btnEnd) {
    btnEnd.classList.add("hidden");
  }
  if (btnComuneEnd) {
    btnComuneEnd.disabled = isTerminata;
    btnComuneEnd.textContent = isTerminata ? "🏁 Corsa Terminata" : "🏁 Termina Corsa";
  }
  if (btnDriverEnd) {
    btnDriverEnd.disabled = isTerminata;
    btnDriverEnd.textContent = isTerminata ? "🏁 Corsa Già Terminata" : "🏁 Termina Corsa & Sincronizza Firebase";
  }
  const tot = state.students.length;
  const reg = state.students.filter((s) => s.status === "a_bordo" || s.status === "sceso").length;
  if (totEl) totEl.textContent = String(tot);
  if (regEl) regEl.textContent = String(reg);
} /* -------------------- 1. AREA GENITORI -------------------- */ function normalizePhoneDigits(val) { return String(val || "").replace(/\D+/g, ""); } function showParentLoginError(msg) { const errEl = document.getElementById("parent-login-error"); if (!errEl) { alert(msg); return; } errEl.textContent = msg; errEl.classList.remove("hidden"); } function clearParentLoginError() { const errEl = document.getElementById("parent-login-error"); if (errEl) { errEl.textContent = ""; errEl.classList.add("hidden"); } } function renderParentDropdown() { /* Accesso riservato per singolo codice tessera: nessun elenco pubblico di altri alunni */ } function selectStudentFromDropdown(code) { if (code) loginParent(code); } function loginParent(forcedCode) {
  const inputVal = document.getElementById("parent-code-input")?.value || "";
  const pinVal = (document.getElementById("parent-pin-input")?.value || "").trim();
  const code = (forcedCode || inputVal).trim().toUpperCase();
  if (!code) {
    state.selectedStudentCode = null;
    renderParentDashboard();
    showParentLoginError("Inserisci il codice tessera personale del tuo figlio.");
    return;
  }
  const student = getStudentByCode(code);
  if (!student) {
    state.selectedStudentCode = null;
    renderParentDashboard();
    showParentLoginError("Codice tessera non trovato. Verifica il codice riportato sulla tessera del tuo figlio.");
    return;
  }
  const expectedPin = getStudentParentPin(student);
  if (!pinVal) {
    state.selectedStudentCode = null;
    renderParentDashboard();
    showParentLoginError("Inserisci il PIN genitore assegnato dall'amministratore.");
    return;
  }
  if (pinVal !== expectedPin) {
    state.selectedStudentCode = null;
    renderParentDashboard();
    showParentLoginError("PIN genitore non valido. Verifica il PIN fornito dall'amministratore.");
    return;
  }
  clearParentLoginError();
  state.selectedStudentCode = student.code;
  const codeInput = document.getElementById("parent-code-input");
  if (codeInput) codeInput.value = student.code;
  renderParentDashboard();
  setTimeout(() => { ensureParentMap(); updateMapAndETA(); }, 80);
} function renderStopSelects() { const altSelect = document.getElementById("p-alt-stop-select"); const newStStopSelect = document.getElementById("new-st-stop"); if (altSelect) { const prev = altSelect.value; altSelect.innerHTML = `<option value="">-- Seleziona fermata ufficiale --</option>`; state.stops.forEach((stop) => { const opt = document.createElement("option"); opt.value = stop.id; opt.textContent = `${stop.name} (${stop.time})`; altSelect.appendChild(opt); }); if (prev) altSelect.value = prev; } if (newStStopSelect) { const prev = newStStopSelect.value; newStStopSelect.innerHTML = `<option value="">-- Fermata abituale --</option>`; state.stops.forEach((stop) => { const opt = document.createElement("option"); opt.value = stop.id; opt.textContent = `${stop.name} (${stop.time})`; newStStopSelect.appendChild(opt); }); if (prev) newStStopSelect.value = prev; } } function renderParentDashboard() { const dash = document.getElementById("parent-dashboard"); if (!dash) return; const student = getStudentByCode(state.selectedStudentCode); if (!student) { dash.classList.add("hidden"); dash.classList.remove("grid"); return; } dash.classList.remove("hidden"); dash.classList.add("grid"); const defaultStop = getStopById(student.defaultStopId); const altStop = student.altStopId ? getStopById(student.altStopId) : null; document.getElementById("p-badge-code").textContent = student.code; document.getElementById("p-name").textContent = student.name; document.getElementById("p-school").textContent = student.school || "Istituto Comprensivo"; document.getElementById("p-stop").textContent = defaultStop ? `${defaultStop.name} (${defaultStop.time})` : "Non assegnata"; const altRow = document.getElementById("p-alt-stop-row"); const altVal = document.getElementById("p-alt-stop-val"); const btnCancelAlt = document.getElementById("btn-cancel-alt-stop"); if (altStop) { altRow.classList.remove("hidden"); altRow.classList.add("flex"); altVal.textContent = `${altStop.name} (${altStop.time})${student.altNote ? " – " + student.altNote : ""}`; if (btnCancelAlt) btnCancelAlt.classList.remove("hidden"); } else { altRow.classList.add("hidden"); altRow.classList.remove("flex"); if (altVal) altVal.textContent = ""; if (btnCancelAlt) btnCancelAlt.classList.add("hidden"); } const statusEl = document.getElementById("p-status"); if (statusEl) { if (student.status === "a_bordo") { statusEl.textContent = "A bordo"; statusEl.className = "font-bold text-emerald-600"; } else if (student.status === "sceso") { statusEl.textContent = "Sceso alla fermata"; statusEl.className = "font-bold text-blue-600"; } else { statusEl.textContent = "In attesa"; statusEl.className = "font-bold text-amber-600"; } } const timeEl = document.getElementById("p-time"); if (timeEl) timeEl.textContent = student.lastUpdate || "-"; renderParentQRCode(getStudentQrPayload(student)); updateMapAndETA(); } function renderParentQRCode(qrValue) {
  const container = document.getElementById("p-qrcode");
  if (!container || typeof QRCode === "undefined") return;
  container.innerHTML = "";
  new QRCode(container, { text: String(qrValue || ""), width: 110, height: 110, correctLevel: QRCode.CorrectLevel.M });
} async function sendExceptionalStop() { const code = state.selectedStudentCode; const altStopId = document.getElementById("p-alt-stop-select")?.value || ""; const altNote = document.getElementById("p-alt-note")?.value.trim() || ""; const feedback = document.getElementById("p-alt-feedback"); if (!code) { alert("Seleziona prima un alunno."); return; } if (!altStopId) { alert("Seleziona una fermata ufficiale del percorso."); return; } await persistStudentUpdate(code, { altStopId, altNote, lastUpdate: nowTime() }); if (feedback) { feedback.textContent = "Variazione inviata all'autista per la corsa di oggi."; feedback.classList.remove("hidden"); setTimeout(() => feedback.classList.add("hidden"), 3500); } } async function cancelExceptionalStop() { const code = state.selectedStudentCode; if (!code) return; const altSelect = document.getElementById("p-alt-stop-select"); const altNote = document.getElementById("p-alt-note"); if (altSelect) altSelect.value = ""; if (altNote) altNote.value = ""; await persistStudentUpdate(code, { altStopId: null, altNote: "", lastUpdate: nowTime() }); } /* -------------------- MAPPA LEAFLET & ETA -------------------- */ let currentTileLayer = null;
let fallbackTileLayer = null;
let currentTileMode = "voyager";

function updateMapTileStatus(msg) {
  const el = document.getElementById("map-tile-status");
  if (el && msg) el.textContent = msg;
}

function createMapTileLayer(mode = "voyager") {
  if (mode === "osm") {
    return L.tileLayer("https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png", {
      subdomains: "abc",
      maxZoom: 19,
      crossOrigin: true,
      attribution: "&copy; OpenStreetMap"
    });
  }
  if (mode === "light") {
    return L.tileLayer("https://{s}.basemaps.cartocdn.com/light_all/{z}/{x}/{y}{r}.png", {
      subdomains: "abcd",
      maxZoom: 20,
      crossOrigin: true,
      attribution: "&copy; OpenStreetMap &copy; CARTO"
    });
  }
  return L.tileLayer("https://{s}.basemaps.cartocdn.com/rastertiles/voyager/{z}/{x}/{y}{r}.png", {
    subdomains: "abcd",
    maxZoom: 20,
    crossOrigin: true,
    attribution: "&copy; OpenStreetMap &copy; CARTO"
  });
}

function attachTileLayerDiagnostics(layer, modeLabel) {
  let loadedTiles = 0;
  let errorTiles = 0;
  layer.on("tileload", () => {
    loadedTiles += 1;
    updateMapTileStatus(`Strade ${modeLabel}: ${loadedTiles} riquadri`);
  });
  layer.on("tileerror", () => {
    errorTiles += 1;
    if (loadedTiles === 0 && errorTiles >= 2) {
      updateMapTileStatus(`Blocco/errore tasselli ${modeLabel}`);
      if (!fallbackTileLayer && parentMap) {
        const altMode = modeLabel === "OSM" ? "voyager" : "osm";
        fallbackTileLayer = createMapTileLayer(altMode);
        fallbackTileLayer.addTo(parentMap);
        fallbackTileLayer.bringToBack();
      }
    }
  });
}

function switchMapTileLayer(mode) {
  currentTileMode = mode || "voyager";
  if (!parentMap || typeof L === "undefined") return;
  if (currentTileLayer) {
    parentMap.removeLayer(currentTileLayer);
  }
  if (fallbackTileLayer) {
    parentMap.removeLayer(fallbackTileLayer);
    fallbackTileLayer = null;
  }
  currentTileLayer = createMapTileLayer(currentTileMode);
  attachTileLayerDiagnostics(currentTileLayer, currentTileMode.toUpperCase());
  currentTileLayer.addTo(parentMap);
  currentTileLayer.bringToBack();
  parentMap.invalidateSize(true);
}

function centerMapOnBus() {
  if (!parentMap) return;
  const lat = Number(state.bus.lat || 41.9942);
  const lng = Number(state.bus.lng || 13.0165);
  parentMap.setView([lat, lng], 16);
  parentMap.invalidateSize(true);
}

function ensureParentMap() {
  const mapEl = document.getElementById("parent-map");
  if (!mapEl || typeof L === "undefined") return;
  if (!parentMap) {
    const startLat = Number(state.bus.lat || 41.9942);
    const startLng = Number(state.bus.lng || 13.0165);
    parentMap = L.map("parent-map", { preferCanvas: false }).setView([startLat, startLng], 15);
    currentTileLayer = createMapTileLayer(currentTileMode);
    attachTileLayerDiagnostics(currentTileLayer, currentTileMode.toUpperCase());
    currentTileLayer.addTo(parentMap);
    currentTileLayer.bringToBack();

    stopsLayerGroup = L.layerGroup().addTo(parentMap);
    routePolyline = L.polyline([], { color: "#f59e0b", weight: 4, dashArray: "6, 6" }).addTo(parentMap);
    const busIcon = L.divIcon({
      html: `<div style="background:#0f172a;color:#fbbf24;border:2px solid #fff;border-radius:9999px;width:36px;height:36px;display:flex;align-items:center;justify-content:center;font-size:18px;box-shadow:0 4px 10px rgba(0,0,0,.35);">🚌</div>`,
      className: "",
      iconSize: [36, 36],
      iconAnchor: [18, 18]
    });
    busMarker = L.marker([startLat, startLng], { icon: busIcon })
      .addTo(parentMap)
      .bindPopup("Scuolabus Marano Equo");
  }
  setTimeout(() => {
    if (parentMap) {
      parentMap.invalidateSize(true);
    }
  }, 150);
} 
let proximityAlertTriggeredKey = null;

function playProximityBeep() {
  try {
    const AudioCtx = window.AudioContext || window.webkitAudioContext;
    if (!AudioCtx) return;
    const ctx = new AudioCtx();
    const osc = ctx.createOscillator();
    const gain = ctx.createGain();
    osc.type = "sine";
    osc.frequency.setValueAtTime(880, ctx.currentTime);
    gain.gain.setValueAtTime(0.08, ctx.currentTime);
    osc.connect(gain);
    gain.connect(ctx.destination);
    osc.start();
    osc.stop(ctx.currentTime + 0.25);
  } catch (_) {}
}

async function requestParentProximityNotificationPermission() {
  const statusEl = document.getElementById("p-prox-status");
  if (!("Notification" in window)) {
    if (statusEl) statusEl.textContent = "Solo in-app";
    alert("Questo browser non supporta le notifiche di sistema: riceverai comunque l'avviso visivo e sonoro nella pagina.");
    return;
  }
  try {
    const perm = await Notification.requestPermission();
    if (perm === "granted") {
      if (statusEl) statusEl.textContent = "Notifiche OK";
      new Notification("Scuolabus Marano Equo", {
        body: "Avviso 500m attivato: ti informeremo quando lo scuolabus si avvicina alla fermata scelta."
      });
    } else if (statusEl) {
      statusEl.textContent = "Solo in-app";
    }
  } catch (_) {
    if (statusEl) statusEl.textContent = "Solo in-app";
  }
}

function resetProximityAlertTrigger() {
  proximityAlertTriggeredKey = null;
  const box = document.getElementById("p-prox-alert-box");
  const msgEl = document.getElementById("p-prox-message");
  const statusEl = document.getElementById("p-prox-status");
  if (box) box.className = "bg-emerald-50 border border-emerald-200 rounded-xl p-3.5 space-y-2 transition";
  if (statusEl) {
    statusEl.textContent = "In attesa (<500m)";
    statusEl.className = "text-[11px] font-bold px-2 py-0.5 rounded-full bg-emerald-100 text-emerald-800";
  }
  if (msgEl) {
    msgEl.textContent = "Avviso ripristinato: suonerà e comparirà non appena il bus sarà a 500 m o meno dalla fermata.";
  }
}

function evaluateProximity500mAlert(student, targetStop, distMeters) {
  const box = document.getElementById("p-prox-alert-box");
  const msgEl = document.getElementById("p-prox-message");
  const statusEl = document.getElementById("p-prox-status");
  if (!box || !msgEl || !statusEl || !targetStop) return;

  const hasLiveSource = state.bus && (state.bus.mode === "gps" || state.bus.mode === "sim" || Boolean(state.bus.updatedAt));
  if (!hasLiveSource) {
    box.className = "bg-slate-50 border border-slate-200 rounded-xl p-3.5 space-y-2 transition";
    statusEl.textContent = "In attesa GPS";
    statusEl.className = "text-[11px] font-bold px-2 py-0.5 rounded-full bg-slate-200 text-slate-700";
    msgEl.textContent = `Fermata monitorata: ${targetStop.name} (soglia avviso: 500 m).`;
    return;
  }

  if (distMeters <= 500) {
    box.className = "bg-amber-100 border-2 border-amber-500 rounded-xl p-3.5 space-y-2 transition shadow-sm";
    statusEl.textContent = `ENTRO 500m (${distMeters}m)`;
    statusEl.className = "text-[11px] font-extrabold px-2 py-0.5 rounded-full bg-amber-500 text-slate-950";
    const childLabel = student ? `${student.name} – ` : "";
    msgEl.textContent = `🚨 ${childLabel}Lo scuolabus è a ${distMeters} metri dalla fermata "${targetStop.name}"!`;

    const alertKey = `${student ? student.code : "all"}:${targetStop.id}:${state.corsa}`;
    if (proximityAlertTriggeredKey !== alertKey) {
      proximityAlertTriggeredKey = alertKey;
      playProximityBeep();
      if ("Notification" in window && Notification.permission === "granted") {
        try {
          new Notification("Scuolabus a meno di 500 metri", {
            body: `${childLabel}Il bus è a ${distMeters} m dalla fermata ${targetStop.name}.`
          });
        } catch (_) {}
      }
    }
  } else {
    box.className = "bg-emerald-50 border border-emerald-200 rounded-xl p-3.5 space-y-2 transition";
    statusEl.textContent = `${distMeters}m (soglia 500m)`;
    statusEl.className = "text-[11px] font-bold px-2 py-0.5 rounded-full bg-emerald-100 text-emerald-800";
    msgEl.textContent = `Fermata "${targetStop.name}" a ${distMeters} m: l'avviso scatterà entro 500 m.`;
  }
}


let lastGeocodedCoordKey = "";
let currentBusStreetLabel = "Piazza Vittorio Emanuele, Marano Equo";
let reverseGeocodeTimer = null;

function formatStreetLabel(rawLabel) {
  if (!rawLabel) return "Marano Equo (RM)";
  const parts = String(rawLabel).split(",").map((p) => p.trim()).filter(Boolean);
  if (!parts.length) return "Marano Equo (RM)";
  const filtered = parts.filter((p) => !/^\d{5}$/.test(p) && p.toLowerCase() !== "italia" && p.toLowerCase() !== "lazio" && p.toLowerCase() !== "città metropolitana di roma capitale");
  return filtered.slice(0, 2).join(", ") || parts[0];
}

function findNearestKnownStreet(lat, lng) {
  if (!Array.isArray(MARANO_KNOWN_STREETS) || !MARANO_KNOWN_STREETS.length) return null;
  let best = null;
  let bestMeters = Infinity;
  MARANO_KNOWN_STREETS.forEach((st) => {
    const dMeters = Math.round(haversineKm(lat, lng, st.lat, st.lng) * 1000);
    if (dMeters < bestMeters) {
      bestMeters = dMeters;
      best = st;
    }
  });
  return best ? { street: best.label, meters: bestMeters } : null;
}

function applyBusStreetUI(streetText) {
  currentBusStreetLabel = streetText || "Marano Equo (RM)";
  const pEl = document.getElementById("p-bus-street");
  const dEl = document.getElementById("driver-bus-street");
  if (pEl) pEl.textContent = currentBusStreetLabel;
  if (dEl) dEl.textContent = `🛣️ Strada attuale: ${currentBusStreetLabel}`;
}

async function resolveBusStreetName(lat, lng) {
  const numLat = Number(lat);
  const numLng = Number(lng);
  if (Number.isNaN(numLat) || Number.isNaN(numLng)) return;

  const nearestStop = state.stops.reduce((acc, s) => {
    const m = Math.round(haversineKm(numLat, numLng, s.lat, s.lng) * 1000);
    return (!acc || m < acc.meters) ? { stop: s, meters: m } : acc;
  }, null);

  const nearestKnown = findNearestKnownStreet(numLat, numLng);
  if (nearestStop && nearestStop.meters <= 45) {
    applyBusStreetUI(`${nearestStop.stop.name} (Marano Equo)`);
  } else if (nearestKnown && nearestKnown.meters <= 180) {
    applyBusStreetUI(nearestKnown.street);
  } else {
    applyBusStreetUI(nearestKnown ? `Pressi ${nearestKnown.street}` : "Marano Equo (RM)");
  }

  const coordKey = `${numLat.toFixed(6)},${numLng.toFixed(6)}`;
  if (coordKey === lastGeocodedCoordKey && !reverseGeocodeTimer) return;
  lastGeocodedCoordKey = coordKey;

  if (reverseGeocodeTimer) clearTimeout(reverseGeocodeTimer);
  reverseGeocodeTimer = setTimeout(async () => {
    try {
      const url = `https://nominatim.openstreetmap.org/reverse?format=jsonv2&zoom=18&addressdetails=1&lat=${encodeURIComponent(numLat)}&lon=${encodeURIComponent(numLng)}`;
      const resp = await fetch(url, { headers: { Accept: "application/json" } });
      if (!resp.ok) return;
      const data = await resp.json();
      const addr = data?.address || {};
      const road = addr.road || addr.pedestrian || addr.footway || addr.path || addr.cycleway || addr.neighbourhood || addr.suburb || addr.hamlet || addr.village;
      const town = addr.town || addr.city || addr.municipality || "Marano Equo";
      if (road) {
        const cleanRoad = `${road}, ${town}`;
        if (nearestKnown && nearestKnown.meters <= 80 && !String(road).toLowerCase().includes("unnamed")) {
          applyBusStreetUI(cleanRoad);
        } else if (!String(road).toLowerCase().includes("unnamed")) {
          applyBusStreetUI(cleanRoad);
        }
      } else if (data?.display_name) {
        applyBusStreetUI(formatStreetLabel(data.display_name));
      }
    } catch (_) {
      // Mantiene il rilevamento locale/fermata già impostato
    }
  }, 250);
}

function updateMapAndETA() { resolveBusStreetName(state.bus.lat, state.bus.lng); const badge = document.getElementById("bus-live-badge"); const etaEl = document.getElementById("p-eta"); const distEl = document.getElementById("p-dist"); if (badge) { if (state.bus.mode === "gps") { badge.textContent = "GPS Reale Attivo"; badge.className = "text-xs font-semibold bg-emerald-100 text-emerald-800 px-3 py-1 rounded-full"; } else if (state.bus.mode === "sim") { badge.textContent = "Simulazione Percorso Attiva"; badge.className = "text-xs font-semibold bg-amber-100 text-amber-900 px-3 py-1 rounded-full"; } else { badge.textContent = "GPS in attesa"; badge.className = "text-xs font-semibold bg-slate-100 text-slate-600 px-3 py-1 rounded-full"; } } if (parentMap && busMarker) { busMarker.setLatLng([state.bus.lat, state.bus.lng]); parentMap.invalidateSize(); } if (stopsLayerGroup && routePolyline) { stopsLayerGroup.clearLayers(); const coords = []; state.stops.forEach((stop, idx) => { coords.push([stop.lat, stop.lng]); const circle = L.circleMarker([stop.lat, stop.lng], { radius: 7, color: "#0f172a", weight: 2, fillColor: "#fbbf24", fillOpacity: 0.95 }).bindPopup(`<strong>${idx + 1}. ${stop.name}</strong>
<br/>Orario: ${stop.time}`); stopsLayerGroup.addLayer(circle); }); routePolyline.setLatLngs(coords); } const student = getStudentByCode(state.selectedStudentCode); const targetStop = student ? getStopById(student.altStopId || student.defaultStopId) : state.stops[0] || null; if (parentMap && targetStop) { if (!studentStopMarker) { studentStopMarker = L.circleMarker([targetStop.lat, targetStop.lng], { radius: 11, color: "#1d4ed8", weight: 3, fillColor: "#60a5fa", fillOpacity: 0.45 }).addTo(parentMap); } else { studentStopMarker.setLatLng([targetStop.lat, targetStop.lng]); } studentStopMarker.bindPopup(`Fermata alunno: <strong>${targetStop.name}</strong>`); } if (!targetStop || !etaEl || !distEl) return;
const distKm = haversineKm(state.bus.lat, state.bus.lng, targetStop.lat, targetStop.lng);
const distMeters = Math.round(distKm * 1000);
const avgSpeedKmH = 22;
const etaMin = Math.max(1, Math.round((distKm / avgSpeedKmH) * 60));
const fixLabelParent = formatGpsFixTimeLabel(state.bus.updatedAt, state.bus.mode);
const pFixEl = document.getElementById("p-gps-last-fix");
if (pFixEl) pFixEl.textContent = `🕒 Ultimo fix GPS: ${fixLabelParent}`;
if (distKm < 0.05) {
  etaEl.textContent = "In arrivo / Alla fermata";
  distEl.textContent = `Fermata: ${targetStop.name} (${distMeters} m)`;
} else {
  etaEl.textContent = `Circa ${etaMin} min`;
  distEl.textContent = `Fermata: ${targetStop.name} · Distanza: ${distKm.toFixed(2)} km (${distMeters} m)`;
}
evaluateProximity500mAlert(student, targetStop, distMeters); } /* -------------------- 2. AREA AUTISTA: GPS & SIMULAZIONE -------------------- */ function formatGpsFixTimeLabel(updatedAtIso, mode) {
  if (!updatedAtIso && (!mode || mode === "off")) {
    return "In attesa di segnale";
  }
  const parsedDate = updatedAtIso ? new Date(updatedAtIso) : new Date();
  const safeDate = Number.isNaN(parsedDate.getTime()) ? new Date() : parsedDate;
  return safeDate.toLocaleTimeString("it-IT", { hour: "2-digit", minute: "2-digit", second: "2-digit" });
}

function renderDriverGpsStatus() {
  const stateBadge = document.getElementById("driver-gps-state");
  const coordsBox = document.getElementById("driver-coords");
  const fixBox = document.getElementById("driver-gps-last-fix");
  if (stateBadge) {
    if (state.bus.mode === "gps") {
      stateBadge.textContent = "GPS REALE";
      stateBadge.className = "text-xs font-bold px-2.5 py-1 rounded-full bg-emerald-100 text-emerald-800";
    } else if (state.bus.mode === "sim") {
      stateBadge.textContent = "SIMULAZIONE";
      stateBadge.className = "text-xs font-bold px-2.5 py-1 rounded-full bg-amber-100 text-amber-900";
    } else {
      stateBadge.textContent = "SPENTO";
      stateBadge.className = "text-xs font-bold px-2.5 py-1 rounded-full bg-slate-100 text-slate-600";
    }
  }
  if (coordsBox) {
    coordsBox.textContent = `Lat: ${Number(state.bus.lat).toFixed(6)} · Lng: ${Number(state.bus.lng).toFixed(6)} (Marano Equo)`;
  }
  if (fixBox) {
    fixBox.textContent = `🕒 Ultimo fix GPS: ${formatGpsFixTimeLabel(state.bus.updatedAt, state.bus.mode)}`;
  }
  const btnReal = document.getElementById("btn-real-gps");
  const btnSim = document.getElementById("btn-sim-gps");
  if (btnReal) {
    btnReal.textContent = state.bus.mode === "gps" ? "⏹️ Ferma GPS Reale" : "📍 Avvia GPS Reale";
  }
  if (btnSim) {
    btnSim.textContent = state.bus.mode === "sim" ? "⏹️ Ferma Simulazione" : "🚌 Simula Percorso Bus";
  }
  if (state.bus.mode === "gps") {
    setRealGpsDetailUI(realGpsStatusText || "Segnale GPS reale attivo");
  } else if (state.bus.mode === "sim") {
    setRealGpsDetailUI("Modalità simulazione attiva (GPS reale in pausa)");
  } else {
    setRealGpsDetailUI(realGpsStatusText || "In attesa di avvio");
  }
  resolveBusStreetName(state.bus.lat, state.bus.lng);
}

function stopSimLoop() {
  if (simIntervalId) {
    clearInterval(simIntervalId);
    simIntervalId = null;
  }
}

function stopRealGpsLoop() {
  if (realGpsWatchId !== null && navigator.geolocation) {
    navigator.geolocation.clearWatch(realGpsWatchId);
    realGpsWatchId = null;
  }
}

let lastRealGpsAccuracyM = null;
let lastRealGpsSpeedKmh = null;
let realGpsStatusText = "In attesa di avvio";

function setRealGpsDetailUI(msg) {
  realGpsStatusText = msg;
  const el = document.getElementById("driver-gps-detail");
  if (!el) return;
  const accPart = typeof lastRealGpsAccuracyM === "number" && !Number.isNaN(lastRealGpsAccuracyM)
    ? ` · Precisione: ±${Math.round(lastRealGpsAccuracyM)} m`
    : "";
  const spdPart = typeof lastRealGpsSpeedKmh === "number" && !Number.isNaN(lastRealGpsSpeedKmh) && lastRealGpsSpeedKmh > 0.5
    ? ` · Velocità: ${lastRealGpsSpeedKmh.toFixed(1)} km/h`
    : "";
  el.textContent = `📡 ${realGpsStatusText}${accPart}${spdPart}`;
}

async function toggleRealGPS() {
  if (state.bus.mode === "gps" || realGpsWatchId !== null) {
    stopRealGpsLoop();
    lastRealGpsAccuracyM = null;
    lastRealGpsSpeedKmh = null;
    setRealGpsDetailUI("GPS Reale fermato dall'autista");
    await persistBusLocation(state.bus.lat, state.bus.lng, "off");
    return;
  }
  if (!navigator.geolocation) {
    setRealGpsDetailUI("Geolocalizzazione non supportata su questo dispositivo/browser");
    alert("Geolocalizzazione non supportata dal browser.");
    return;
  }
  stopSimLoop();
  stopRealGpsLoop();
  lastGeocodedCoordKey = "";
  lastRealGpsAccuracyM = null;
  lastRealGpsSpeedKmh = null;
  setRealGpsDetailUI("Ricerca segnale satellitare / posizione in corso...");
  state.bus = { ...state.bus, mode: "gps", updatedAt: new Date().toISOString() };
  renderDriverGpsStatus();

  let fallbackSwitched = false;
  let lastSavedLat = null;
  let lastSavedLng = null;
  let lastSavedTs = 0;

  const handleFix = async (pos) => {
    const lat = Number(pos?.coords?.latitude);
    const lng = Number(pos?.coords?.longitude);
    if (Number.isNaN(lat) || Number.isNaN(lng)) return;

    const acc = Number(pos?.coords?.accuracy);
    lastRealGpsAccuracyM = Number.isNaN(acc) ? null : acc;

    const spdMs = Number(pos?.coords?.speed);
    lastRealGpsSpeedKmh = (!Number.isNaN(spdMs) && spdMs >= 0) ? spdMs * 3.6 : null;

    const movedKm = (lastSavedLat !== null && lastSavedLng !== null)
      ? haversineKm(lastSavedLat, lastSavedLng, lat, lng)
      : Infinity;
    const elapsedMs = Date.now() - lastSavedTs;

    if (movedKm < 0.000003 && elapsedMs < 2500) {
      setRealGpsDetailUI("Segnale GPS agganciato (posizione stabile)");
      renderDriverGpsStatus();
      return;
    }

    lastSavedLat = lat;
    lastSavedLng = lng;
    lastSavedTs = Date.now();
    lastGeocodedCoordKey = "";
    setRealGpsDetailUI("Segnale GPS reale attivo e sincronizzato");
    await persistBusLocation(lat, lng, "gps");
  };

  const handleGpsError = (err, sourceLabel) => {
    const code = err?.code;
    console.warn(`Errore GPS (${sourceLabel}):`, err);
    if (code === 1) {
      stopRealGpsLoop();
      setRealGpsDetailUI("Permesso posizione negato: abilita la Posizione per il sito");
      persistBusLocation(state.bus.lat, state.bus.lng, "off");
      alert("Permesso posizione negato dal browser o dal telefono. Consenti l'accesso alla Posizione e riprova.");
      return;
    }
    if (code === 2) {
      setRealGpsDetailUI("Posizione non disponibile (controlla GPS/rete o esci all'aperto)");
    } else if (code === 3) {
      setRealGpsDetailUI("Timeout lettura GPS: nuovo tentativo in corso...");
    } else {
      setRealGpsDetailUI("In attesa di un nuovo fix GPS...");
    }

    if (!fallbackSwitched) {
      fallbackSwitched = true;
      if (realGpsWatchId !== null && navigator.geolocation) {
        try { navigator.geolocation.clearWatch(realGpsWatchId); } catch (_) {}
        realGpsWatchId = null;
      }
      navigator.geolocation.getCurrentPosition(handleFix, () => {}, {
        enableHighAccuracy: false,
        maximumAge: 10000,
        timeout: 15000
      });
      realGpsWatchId = navigator.geolocation.watchPosition(
        handleFix,
        (e2) => handleGpsError(e2, "watch-low"),
        {
          enableHighAccuracy: false,
          maximumAge: 5000,
          timeout: 20000
        }
      );
    }
  };

  navigator.geolocation.getCurrentPosition(
    handleFix,
    (e1) => handleGpsError(e1, "initial-high"),
    {
      enableHighAccuracy: true,
      maximumAge: 0,
      timeout: 12000
    }
  );

  realGpsWatchId = navigator.geolocation.watchPosition(
    handleFix,
    (eWatch) => handleGpsError(eWatch, "watch-high"),
    {
      enableHighAccuracy: true,
      maximumAge: 0,
      timeout: 15000
    }
  );
} function buildSimWaypoints() {
  const baseStops = state.stops.length >= 2
    ? state.stops.map((s) => ({ lat: Number(s.lat), lng: Number(s.lng) })).filter((p) => !Number.isNaN(p.lat) && !Number.isNaN(p.lng))
    : [];
  const rawPoints = baseStops.length >= 2
    ? baseStops
    : [
        { lat: 41.9942, lng: 13.0165 },
        { lat: 41.9958, lng: 13.0148 },
        { lat: 41.9974, lng: 13.0192 },
        { lat: 41.9931, lng: 13.0184 }
      ];
  const dense = [];
  const stepsPerSegment = 4;
  for (let i = 0; i < rawPoints.length; i++) {
    const a = rawPoints[i];
    const b = rawPoints[(i + 1) % rawPoints.length];
    for (let step = 0; step < stepsPerSegment; step++) {
      const t = step / stepsPerSegment;
      dense.push({
        lat: Number((a.lat + (b.lat - a.lat) * t).toFixed(6)),
        lng: Number((a.lng + (b.lng - a.lng) * t).toFixed(6))
      });
    }
  }
  return dense.length ? dense : rawPoints;
}

async function toggleSimGPS() {
  if (state.bus.mode === "sim" || simIntervalId) {
    stopSimLoop();
    await persistBusLocation(state.bus.lat, state.bus.lng, "off");
    return;
  }
  stopRealGpsLoop();
  stopSimLoop();
  const waypoints = buildSimWaypoints();
  simRouteIndex = (simRouteIndex + 1) % waypoints.length;
  const firstWp = waypoints[simRouteIndex];
  persistBusLocation(firstWp.lat, firstWp.lng, "sim");
  simIntervalId = setInterval(() => {
    const currentWaypoints = buildSimWaypoints();
    simRouteIndex = (simRouteIndex + 1) % currentWaypoints.length;
    const wp = currentWaypoints[simRouteIndex];
    persistBusLocation(wp.lat, wp.lng, "sim");
  }, 1500);
} /* -------------------- SCANNER QR AUTISTA -------------------- */
let lastDecodedQrText = "";
let lastDecodedQrAt = 0;

function extractQrCandidateCode(rawValue) {
  let s = String(rawValue || "").trim();
  if (!s) return "";
  if (s.startsWith("{") && s.endsWith("}")) {
    try {
      const obj = JSON.parse(s);
      s = String(obj.qrPayload || obj.qr || obj.code || obj.id || s).trim();
    } catch (_) {}
  }
  const qMatch = /[?&](?:code|qr|payload)=([^&]+)/i.exec(s);
  if (qMatch && qMatch[1]) {
    s = decodeURIComponent(qMatch[1]).trim();
  }
  return s.toUpperCase();
}

let autoCameraStartedForSession = false;

async function ensureCameraPermissionBeforeScan() {
  if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
    return { ok: false, reason: "unsupported" };
  }
  if (navigator.permissions && typeof navigator.permissions.query === "function") {
    try {
      const status = await navigator.permissions.query({ name: "camera" });
      if (status && status.state === "denied") {
        return { ok: false, reason: "denied" };
      }
    } catch (_) {}
  }
  try {
    const permStream = await navigator.mediaDevices.getUserMedia({
      video: { facingMode: { ideal: "environment" } },
      audio: false
    });
    if (permStream) {
      permStream.getTracks().forEach((tr) => tr.stop());
      return { ok: true, reason: "granted" };
    }
  } catch (err) {
    const errName = String(err?.name || "").toLowerCase();
    if (errName.includes("notallowed") || errName.includes("permission")) {
      return { ok: false, reason: "denied" };
    }
    return { ok: false, reason: "error", detail: err?.message || "" };
  }
  return { ok: false, reason: "unknown" };
}

async function maybeAutoStartCameraOnDriverOpen() {
  if (scannerActive || autoCameraStartedForSession) return;
  const autistaPanel = document.getElementById("autista-panel");
  if (!state.autistaUnlocked || !autistaPanel || autistaPanel.classList.contains("hidden")) {
    return;
  }
  if (navigator.permissions && typeof navigator.permissions.query === "function") {
    try {
      const status = await navigator.permissions.query({ name: "camera" });
      if (status && status.state === "denied") {
        return;
      }
    } catch (_) {}
  }
  autoCameraStartedForSession = true;
  await toggleQRScanner();
  if (!scannerActive) {
    setScanFeedbackMsg("Fotocamera non avviata in automatico: tocca '📷 Apri Fotocamera' per autorizzare l'accesso.", "warn");
  }
}

function setScanFeedbackMsg(msg, tone = "neutral") {
  const feedback = document.getElementById("scan-feedback");
  if (!feedback) return;
  feedback.textContent = msg;
  if (tone === "error") {
    feedback.className = "text-xs font-semibold text-rose-600";
  } else if (tone === "success") {
    feedback.className = "text-xs font-semibold text-emerald-700";
  } else if (tone === "warn") {
    feedback.className = "text-xs font-semibold text-amber-700";
  } else {
    feedback.className = "text-xs font-medium text-slate-600";
  }
}

let phoneQrDecodeInterval = null;
let phoneBarcodeDetector = null;
let phoneQrCanvas = null;

function clearPhoneQrLoop() {
  if (phoneQrDecodeInterval) {
    clearInterval(phoneQrDecodeInterval);
    phoneQrDecodeInterval = null;
  }
  phoneBarcodeDetector = null;
  phoneQrCanvas = null;
}

async function decodeQrFromVideoFrame(videoEl) {
  if (!videoEl || videoEl.readyState < 2 || videoEl.videoWidth <= 0 || videoEl.videoHeight <= 0) {
    return null;
  }
  if ("BarcodeDetector" in window) {
    try {
      if (!phoneBarcodeDetector) {
        phoneBarcodeDetector = new BarcodeDetector({ formats: ["qr_code"] });
      }
      const detected = await phoneBarcodeDetector.detect(videoEl);
      if (Array.isArray(detected) && detected.length > 0 && detected[0].rawValue) {
        return detected[0].rawValue;
      }
    } catch (_) {}
  }
  if (typeof Html5Qrcode !== "undefined") {
    try {
      if (!phoneQrCanvas) {
        phoneQrCanvas = document.createElement("canvas");
      }
      const w = videoEl.videoWidth;
      const h = videoEl.videoHeight;
      phoneQrCanvas.width = w;
      phoneQrCanvas.height = h;
      const ctx = phoneQrCanvas.getContext("2d", { willReadFrequently: true });
      if (!ctx) return null;
      ctx.drawImage(videoEl, 0, 0, w, h);
      const dataUrl = phoneQrCanvas.toDataURL("image/png");
      const blobResp = await fetch(dataUrl);
      const blob = await blobResp.blob();
      const file = new File([blob], "frame.png", { type: "image/png" });
      if (typeof html5QrScanner?.scanFileV2 === "function") {
        const res = await html5QrScanner.scanFileV2(file, false);
        if (res && res.decodedText) return res.decodedText;
      } else if (typeof Html5Qrcode.scanFile === "function") {
        const res = await Html5Qrcode.scanFile(file, false);
        if (res) return res;
      }
    } catch (_) {}
  }
  return null;
}

function startPhoneVideoQrLoop(videoEl, onSuccess) {
  clearPhoneQrLoop();
  let busy = false;
  phoneQrDecodeInterval = setInterval(async () => {
    if (busy || !scannerActive || !videoEl) return;
    busy = true;
    try {
      const code = await decodeQrFromVideoFrame(videoEl);
      if (code) {
        await onSuccess(code);
      }
    } catch (_) {}
    finally {
      busy = false;
    }
  }, 350);
}

async function requestCameraStreamFallback() {
  if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
    return null;
  }
  const constraintsList = [
    { video: { facingMode: { exact: "environment" }, width: { ideal: 1280 }, height: { ideal: 720 } }, audio: false },
    { video: { facingMode: { ideal: "environment" }, width: { ideal: 1280 }, height: { ideal: 720 } }, audio: false },
    { video: { facingMode: { ideal: "environment" } }, audio: false },
    { video: { facingMode: { ideal: "user" } }, audio: false },
    { video: true, audio: false }
  ];
  for (const c of constraintsList) {
    try {
      const stream = await navigator.mediaDevices.getUserMedia(c);
      if (stream) return stream;
    } catch (_) {}
  }
  return null;
}

async function startHtml5QrcodeWithFallback(scanner, onSuccess) {
  const qrConfig = {
    fps: 15,
    qrbox: (viewfinderWidth, viewfinderHeight) => {
      const minEdge = Math.min(viewfinderWidth || 280, viewfinderHeight || 280);
      const boxSize = Math.max(180, Math.min(280, Math.floor(minEdge * 0.72)));
      return { width: boxSize, height: boxSize };
    },
    aspectRatio: 1.3333333
  };
  const targets = [
    { facingMode: "environment" },
    { facingMode: "user" }
  ];
  for (const t of targets) {
    try {
      await scanner.start(t, qrConfig, onSuccess, () => {});
      return true;
    } catch (_) {}
  }
  if (typeof Html5Qrcode.getCameras === "function") {
    try {
      const cameras = await Html5Qrcode.getCameras();
      if (Array.isArray(cameras) && cameras.length > 0) {
        const rearCam = cameras.find((cam) => /back|rear|environment|posteriore|0$/i.test(cam.label || "")) || cameras[cameras.length - 1] || cameras[0];
        await scanner.start(rearCam.id, qrConfig, onSuccess, () => {});
        return true;
      }
    } catch (_) {}
  }
  return false;
}

async function toggleQRScanner() {
  const btn = document.getElementById("btn-scanner");
  const readerEl = document.getElementById("qr-reader");
  if (scannerActive) {
    await stopQRScanner();
    if (btn) btn.textContent = "📷 Apri Fotocamera";
    if (readerEl) readerEl.classList.add("hidden");
    setScanFeedbackMsg("Fotocamera chiusa. Puoi usare Foto QR, inserimento manuale o Salita Rapida.", "neutral");
    return;
  }
  if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
    setScanFeedbackMsg("Questo browser non supporta l'accesso diretto alla fotocamera: usa 'Foto QR', il codice manuale o 'Prossimo Ragazzo in Attesa'.", "error");
    return;
  }
  if (window.location.protocol === "file:") {
    setScanFeedbackMsg("Avviso browser: su file:// la fotocamera può essere bloccata. Se non si apre, avvia un server locale (http://localhost) o usa HTTPS.", "warn");
  } else {
    setScanFeedbackMsg("Avvio fotocamera in corso...", "neutral");
  }
  if (readerEl) {
    readerEl.classList.remove("hidden");
    readerEl.innerHTML = "";
  }
  const onSuccess = async (decodedText) => {
    const now = Date.now();
    if (decodedText === lastDecodedQrText && (now - lastDecodedQrAt) < 2200) {
      return;
    }
    lastDecodedQrText = decodedText;
    lastDecodedQrAt = now;
    await processQRScan(decodedText);
  };

  if (typeof Html5Qrcode !== "undefined") {
    html5QrScanner = new Html5Qrcode("qr-reader");
    const started = await startHtml5QrcodeWithFallback(html5QrScanner, onSuccess);
    if (started) {
      scannerActive = true;
      if (btn) btn.textContent = "⏹️ Chiudi Fotocamera";
      setScanFeedbackMsg("Fotocamera del telefono attiva: inquadra il QR code dell'alunno.", "success");
      const videoEl = readerEl ? readerEl.querySelector("video") : null;
      if (videoEl) {
        startPhoneVideoQrLoop(videoEl, onSuccess);
      }
      return;
    }
    try { await html5QrScanner.clear(); } catch (_) {}
    html5QrScanner = null;
  }

  const fallbackStream = await requestCameraStreamFallback();
  if (fallbackStream && readerEl) {
    readerEl.innerHTML = `<div class="relative w-full bg-black"><video id="qr-fallback-video" autoplay playsinline muted class="w-full max-h-72 object-cover bg-black"></video><div class="pointer-events-none absolute inset-0 flex items-center justify-center"><div class="w-48 h-48 border-2 border-amber-400 rounded-2xl shadow-[0_0_0_9999px_rgba(0,0,0,0.35)]"></div></div></div>`;
    const videoEl = document.getElementById("qr-fallback-video");
    if (videoEl) {
      videoEl.srcObject = fallbackStream;
      try { await videoEl.play(); } catch (_) {}
      startPhoneVideoQrLoop(videoEl, onSuccess);
    }
    html5QrScanner = {
      _fallbackStream: fallbackStream,
      stop: async () => {
        clearPhoneQrLoop();
        fallbackStream.getTracks().forEach((tr) => tr.stop());
      },
      clear: async () => {
        clearPhoneQrLoop();
        if (readerEl) readerEl.innerHTML = "";
      }
    };
    scannerActive = true;
    if (btn) btn.textContent = "⏹️ Chiudi Fotocamera";
    setScanFeedbackMsg("Fotocamera attiva con lettore QR continuo: inquadra il QR code.", "success");
    return;
  }

  clearPhoneQrLoop();
  scannerActive = false;
  if (btn) btn.textContent = "📷 Apri Fotocamera";
  if (readerEl) readerEl.classList.add("hidden");
  setScanFeedbackMsg("Fotocamera non disponibile o permesso negato: usa 'Foto QR', digita il codice o usa 'Prossimo Ragazzo in Attesa'.", "error");
}

async function stopQRScanner() {
  clearPhoneQrLoop();
  if (html5QrScanner && scannerActive) {
    try { await html5QrScanner.stop(); } catch (_) {}
    try { await html5QrScanner.clear(); } catch (_) {}
  }
  scannerActive = false;
  html5QrScanner = null;
}

async function scanQRFromFile(event) {
  const file = event.target.files?.[0];
  if (!file) return;
  if (typeof Html5Qrcode === "undefined") {
    setScanFeedbackMsg("Libreria QR non disponibile per leggere l'immagine.", "error");
    event.target.value = "";
    return;
  }
  const readerEl = document.getElementById("qr-reader");
  if (readerEl && readerEl.classList.contains("hidden")) {
    readerEl.classList.remove("hidden");
  }
  const tempScanner = new Html5Qrcode("qr-reader");
  try {
    setScanFeedbackMsg("Lettura QR dall'immagine in corso...", "neutral");
    const decodedText = await tempScanner.scanFile(file, true);
    await processQRScan(decodedText);
  } catch (err) {
    console.warn("Errore lettura QR da file:", err);
    setScanFeedbackMsg("Nessun QR code leggibile nell'immagine: prova una foto più nitida o inserisci il codice.", "error");
  } finally {
    try { await tempScanner.clear(); } catch (_) {}
    if (readerEl && !scannerActive) readerEl.classList.add("hidden");
    event.target.value = "";
  }
}

async function processQRScan(rawCode) {
  const code = extractQrCandidateCode(rawCode);
  if (!code) {
    setScanFeedbackMsg("Inserisci o scansiona un codice QR valido.", "warn");
    return;
  }
  const student = getStudentByCode(code);
  if (!student) {
    setScanFeedbackMsg(`Codice QR "${code}" non trovato tra gli alunni iscritti.`, "error");
    return;
  }
  if (student.status !== "a_bordo") {
    await autoBoardStudentByQR(getStudentQrPayload(student));
    return;
  }
  const nextStatus = "sceso";
  await persistStudentUpdate(student.code, { status: nextStatus, lastUpdate: nowTime() });
  const input = document.getElementById("manual-qr-input");
  if (input) input.value = "";
  setScanFeedbackMsg(`${student.code} – ${student.name}: registrato come SCESO (${state.corsa.toUpperCase()}).`, "success");
}

function showAutoQrTicketPreview(student, actionLabel) {
  const box = document.getElementById("auto-qr-last-ticket");
  const titleEl = document.getElementById("auto-qr-ticket-title");
  const metaEl = document.getElementById("auto-qr-ticket-meta");
  const qrCanvas = document.getElementById("auto-qr-ticket-canvas");
  if (!box || !titleEl || !metaEl || !qrCanvas || !student) return;
  const qrVal = getStudentQrPayload(student);
  box.classList.remove("hidden");
  titleEl.textContent = `${student.code} – ${student.name} (${actionLabel})`;
  metaEl.textContent = `QR: ${qrVal} · ${nowTime()}`;
  if (typeof QRCode !== "undefined") {
    qrCanvas.innerHTML = "";
    new QRCode(qrCanvas, { text: qrVal, width: 54, height: 54, correctLevel: QRCode.CorrectLevel.M });
  }
}

async function autoBoardStudentByQR(rawCode) {
  const code = extractQrCandidateCode(rawCode);
  if (!code) {
    setScanFeedbackMsg("Codice QR non valido per la timbratura di salita.", "warn");
    return false;
  }
  const student = getStudentByCode(code);
  if (!student) {
    setScanFeedbackMsg(`Alunno con codice QR "${code}" non trovato.`, "error");
    return false;
  }
  await persistStudentUpdate(student.code, { status: "a_bordo", lastUpdate: nowTime() });
  const input = document.getElementById("manual-qr-input");
  if (input) input.value = "";
  showAutoQrTicketPreview(student, "A BORDO");
  setScanFeedbackMsg(`⚡ ${student.code} – ${student.name}: timbrato A BORDO tramite QR (${getStudentQrPayload(student)}).`, "success");
  return true;
}

async function autoBoardNextWaitingStudentQR() {
  const candidate = state.students.find((s) => s.status === "in_attesa") || state.students.find((s) => s.status !== "a_bordo");
  if (!candidate) {
    setScanFeedbackMsg("Tutti gli alunni risultano già a bordo.", "success");
    return false;
  }
  return await autoBoardStudentByQR(getStudentQrPayload(candidate));
}

async function setStudentStatus(code, status) {
  const validStatuses = ["in_attesa", "a_bordo", "sceso"];
  if (!validStatuses.includes(status)) return;
  const student = getStudentByCode(code);
  if (!student) return;
  await persistStudentUpdate(student.code, { status, lastUpdate: nowTime() });
  if (status === "a_bordo") {
    showAutoQrTicketPreview(student, "A BORDO");
    setScanFeedbackMsg(`${student.code} – ${student.name}: impostato A BORDO.`, "success");
  } else if (status === "sceso") {
    showAutoQrTicketPreview(student, "SCESO");
    setScanFeedbackMsg(`${student.code} – ${student.name}: impostato SCESO.`, "success");
  } else {
    setScanFeedbackMsg(`${student.code} – ${student.name}: stato reimpostato IN ATTESA.`, "neutral");
  }
}

/* -------------------- VISTE AUTISTA -------------------- */ async function setCorsaFromDriver(corsaVal) {
  const targetCorsa = corsaVal === "ritorno" ? "ritorno" : "andata";
  await persistCorsa(targetCorsa, "in_corso", null);
  renderDriverViews();
}

function syncDriverCorsaButtons() {
  const btnAndata = document.getElementById("btn-driver-corsa-andata");
  const btnRitorno = document.getElementById("btn-driver-corsa-ritorno");
  const isRitorno = state.corsa === "ritorno";
  if (btnAndata) {
    btnAndata.className = !isRitorno
      ? "px-3 py-2 rounded-xl text-xs font-bold bg-sky-600 text-white border border-sky-700 ring-2 ring-sky-300 transition"
      : "px-3 py-2 rounded-xl text-xs font-semibold bg-sky-100 hover:bg-sky-200 text-sky-950 border border-sky-200 transition";
  }
  if (btnRitorno) {
    btnRitorno.className = isRitorno
      ? "px-3 py-2 rounded-xl text-xs font-bold bg-amber-500 text-slate-950 border border-amber-600 ring-2 ring-amber-300 transition"
      : "px-3 py-2 rounded-xl text-xs font-semibold bg-amber-100 hover:bg-amber-200 text-amber-950 border border-amber-300 transition";
  }
}

function renderDriverViews() { syncDriverCorsaButtons(); renderDriverAltStops(); renderMissingStudents(); renderDriverStudentsTable(); } function renderDriverAltStops() { const box = document.getElementById("driver-alt-stops-box"); const countBadge = document.getElementById("alt-stops-count"); const listEl = document.getElementById("driver-alt-stops-list"); if (!box || !countBadge || !listEl) return; const variations = state.students.filter((s) => Boolean(s.altStopId)); countBadge.textContent = `${variations.length} ${variations.length === 1 ? "variazione" : "variazioni"}`; if (variations.length === 0) { box.classList.add("hidden"); listEl.innerHTML = ""; return; } box.classList.remove("hidden"); listEl.innerHTML = variations .map((st) => { const origStop = getStopById(st.defaultStopId); const newStop = getStopById(st.altStopId); return ` <div class="bg-white border border-amber-300 rounded-xl p-3 text-xs space-y-1">
<div class="font-bold text-slate-900">${st.code} – ${st.name}</div>
<div class="text-slate-500">Abituale: ${origStop ? origStop.name : "-"}</div>
<div class="font-bold text-amber-900">Nuova discesa: ${newStop ? newStop.name + " (" + newStop.time + ")" : "-"}</div> ${st.altNote ? `<div class="italic text-slate-600">"${st.altNote}"</div>` : ""} </div> `; }) .join(""); } function renderMissingStudents() { const box = document.getElementById("missing-box"); const countEl = document.getElementById("missing-count"); const listEl = document.getElementById("missing-list"); if (!box || !countEl || !listEl) return; const isRitorno = state.corsa === "ritorno"; const missing = isRitorno ? state.students.filter((s) => s.status !== "a_bordo") : []; box.classList.toggle("hidden", !isRitorno); countEl.textContent = `${missing.length} mancanti`; if (!isRitorno) { listEl.innerHTML = ""; return; } if (missing.length === 0) { listEl.innerHTML = `<div class="col-span-full text-xs font-semibold text-emerald-700 bg-emerald-50 border border-emerald-200 rounded-xl p-3">Tutti gli alunni previsti per il ritorno risultano a bordo.</div>`; return; } listEl.innerHTML = missing .map((st) => { const stop = getStopById(st.altStopId || st.defaultStopId); return ` <div class="bg-white border border-rose-200 rounded-xl p-3 flex items-center justify-between gap-2">
<div>
<div class="text-xs font-mono font-bold text-rose-700">${st.code}</div>
<div class="text-sm font-bold text-slate-900">${st.name}</div>
<div class="text-xs text-slate-500">${stop ? stop.name : "Fermata N/D"}${st.phone ? " · Tel: " + st.phone : ""}</div>
</div>
<button onclick="setStudentStatus('${st.code}', 'a_bordo')" class="bg-rose-600 hover:bg-rose-700 text-white text-xs font-semibold px-3 py-1.5 rounded-lg shrink-0"> A Bordo </button>
</div> `; }) .join(""); } function renderDriverStudentsTable() { const tbody = document.getElementById("driver-students-table"); if (!tbody) return; tbody.innerHTML = state.students .map((st) => { const effectiveStop = getStopById(st.altStopId || st.defaultStopId); const isAlt = Boolean(st.altStopId); let badgeHtml = `<span class="px-2.5 py-1 rounded-full text-xs font-semibold bg-amber-100 text-amber-800">In attesa</span>`; if (st.status === "a_bordo") { badgeHtml = `<span class="px-2.5 py-1 rounded-full text-xs font-semibold bg-emerald-100 text-emerald-800">A bordo</span>`; } else if (st.status === "sceso") { badgeHtml = `<span class="px-2.5 py-1 rounded-full text-xs font-semibold bg-blue-100 text-blue-800">Sceso</span>`; } return ` <tr>
<td class="py-2.5 px-3 font-mono text-xs font-bold text-slate-700">${st.code}</td>
<td class="py-2.5 px-3 font-semibold text-slate-900">${st.name}</td>
<td class="py-2.5 px-3 text-xs"> ${effectiveStop ? effectiveStop.name : "-"} ${isAlt ? `<span class="ml-1 px-1.5 py-0.5 rounded bg-amber-100 text-amber-900 font-bold">VAR</span>` : ""} </td>
<td class="py-2.5 px-3">${badgeHtml}</td>
<td class="py-2.5 px-3 text-right space-x-1 whitespace-nowrap">
<button onclick="autoBoardStudentByQR('${st.code}')" class="px-2.5 py-1 rounded-lg text-xs font-semibold bg-emerald-50 hover:bg-emerald-100 text-emerald-800 border border-emerald-200"> Sali </button>
<button onclick="setStudentStatus('${st.code}', 'sceso')" class="px-2.5 py-1 rounded-lg text-xs font-semibold bg-blue-50 hover:bg-blue-100 text-blue-800 border border-blue-200"> Scendi </button>
<button onclick="setStudentStatus('${st.code}', 'in_attesa')" class="px-2.5 py-1 rounded-lg text-xs font-semibold bg-slate-50 hover:bg-slate-100 text-slate-700 border border-slate-200"> Reset </button>
</td>
</tr> `; }) .join(""); } /* -------------------- 3. AREA COMUNE -------------------- */ 
const DRIVER_PIN_STORAGE_KEY = "scuolabus_marano_equo_driver_pin_v1";
let currentDriverPin = "5729";

function sanitizeDriverPin(val) {
  const digits = String(val || "").replace(/\D+/g, "").slice(0, 8);
  return digits.length >= 4 ? digits : null;
}

function syncDriverPinUI() {
  const disp = document.getElementById("comune-driver-pin-display");
  const inp = document.getElementById("comune-driver-pin-input");
  const hint = document.getElementById("lock-driver-pin-hint");
  if (disp) disp.textContent = currentDriverPin;
  if (hint) hint.textContent = currentDriverPin;
  if (inp && !inp.value) inp.placeholder = `PIN attuale: ${currentDriverPin}`;
}

function loadDriverPinLocal() {
  try {
    const saved = sanitizeDriverPin(localStorage.getItem(DRIVER_PIN_STORAGE_KEY));
    if (saved) currentDriverPin = saved;
  } catch (_) {}
  syncDriverPinUI();
}

function setDriverPinFeedback(msg, isError = false) {
  const el = document.getElementById("comune-driver-pin-feedback");
  if (!el) return;
  el.textContent = msg;
  el.className = isError
    ? "text-xs font-semibold rounded-xl px-3 py-2 bg-rose-50 text-rose-700 border border-rose-200"
    : "text-xs font-semibold rounded-xl px-3 py-2 bg-emerald-50 text-emerald-800 border border-emerald-200";
  el.classList.remove("hidden");
}

async function applyAndPersistDriverPin(newPin) {
  const clean = sanitizeDriverPin(newPin);
  if (!clean) {
    setDriverPinFeedback("Inserisci un PIN numerico da 4 a 8 cifre.", true);
    return false;
  }
  currentDriverPin = clean;
  try {
    localStorage.setItem(DRIVER_PIN_STORAGE_KEY, currentDriverPin);
  } catch (_) {}
  syncDriverPinUI();
  setDriverPinFeedback(`PIN Autista aggiornato a "${currentDriverPin}" e sincronizzato.`, false);

  if (firebaseReady && db) {
    try {
      await db.collection("config").doc("autista").set({ pin: currentDriverPin, updatedAt: new Date().toISOString() }, { merge: true });
    } catch (err) {
      handleFirestoreError(err, "persistDriverPin");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/config/driverPin").set(currentDriverPin);
    } catch (_) {}
  }
  return true;
}

async function saveDriverPinFromComune() {
  const val = document.getElementById("comune-driver-pin-input")?.value || "";
  const ok = await applyAndPersistDriverPin(val);
  if (ok) {
    const inp = document.getElementById("comune-driver-pin-input");
    if (inp) inp.value = "";
  }
}

async function generateRandomDriverPinFromComune() {
  const rnd = String(Math.floor(1000 + Math.random() * 9000));
  const inp = document.getElementById("comune-driver-pin-input");
  if (inp) inp.value = rnd;
  await applyAndPersistDriverPin(rnd);
}

function startDriverPinListeners() {
  if (firebaseReady && db) {
    db.collection("config").doc("autista").onSnapshot((doc) => {
      if (!doc.exists) return;
      const pin = sanitizeDriverPin(doc.data()?.pin);
      if (pin && pin !== currentDriverPin) {
        currentDriverPin = pin;
        
        syncDriverPinUI();
      }
    }, () => {});
  }
  if (rtdb) {
    rtdb.ref("scuolabus/config/driverPin").on("value", (snap) => {
      const pin = sanitizeDriverPin(snap.val());
      if (pin && pin !== currentDriverPin) {
        currentDriverPin = pin;
        
        syncDriverPinUI();
      }
    }, () => {});
  }
}

function unlockAutista() {
  loadDriverPinLocal();
  const pinInput = document.getElementById("autista-pin");
  const pin = (pinInput?.value || "").trim();
  if (pin !== currentDriverPin) {
    alert("PIN autista errato. Verifica il PIN impostato dal Comune.");
    return;
  }
  state.autistaUnlocked = true;
  document.getElementById("autista-lock")?.classList.add("hidden");
  document.getElementById("autista-panel")?.classList.remove("hidden");
  renderDriverGpsStatus();
  renderDriverViews();
  // Avvio fotocamera su richiesta esplicita del pulsante
}


function syncAdminPinUI() {
  if (!COMUNE_PIN) COMUNE_PIN = "8492";
  const disp = document.getElementById("comune-admin-pin-display");
  const lockPinEl = document.getElementById("comune-lock-active-pin");
  const loginInp = document.getElementById("comune-pin");
  const inp = document.getElementById("comune-admin-pin-input");
  if (disp) disp.textContent = COMUNE_PIN;
  if (lockPinEl) lockPinEl.textContent = COMUNE_PIN;
  if (loginInp && !loginInp.value) loginInp.value = COMUNE_PIN;
  if (inp && !inp.value) inp.placeholder = `PIN attuale: ${COMUNE_PIN}`;
}

function loadAdminPinLocal() {
  try {
    const saved = sanitizeDriverPin(localStorage.getItem(ADMIN_PIN_STORAGE_KEY));
    if (saved) COMUNE_PIN = saved;
  } catch (_) {}
  syncAdminPinUI();
}

function setAdminPinFeedback(msg, isError = false) {
  const el = document.getElementById("comune-admin-pin-feedback");
  if (!el) return;
  el.textContent = msg;
  el.className = isError
    ? "text-xs font-semibold rounded-xl px-3 py-2 bg-rose-50 text-rose-700 border border-rose-200"
    : "text-xs font-semibold rounded-xl px-3 py-2 bg-emerald-50 text-emerald-800 border border-emerald-200";
  el.classList.remove("hidden");
}

async function applyAndPersistAdminPin(newPin) {
  const clean = sanitizeDriverPin(newPin);
  if (!clean) {
    setAdminPinFeedback("Inserisci un PIN amministratore numerico da 4 a 8 cifre.", true);
    return false;
  }
  COMUNE_PIN = clean;
  try {
    localStorage.setItem(ADMIN_PIN_STORAGE_KEY, COMUNE_PIN);
  } catch (_) {}
  syncAdminPinUI();
  setAdminPinFeedback(`PIN Amministratore aggiornato a "${COMUNE_PIN}" e sincronizzato.`, false);

  if (firebaseReady && db) {
    try {
      await db.collection("config").doc("comune").set({ pin: COMUNE_PIN, updatedAt: new Date().toISOString() }, { merge: true });
    } catch (err) {
      handleFirestoreError(err, "persistAdminPin");
    }
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/config/adminPin").set(COMUNE_PIN);
    } catch (_) {}
  }
  return true;
}

async function saveAdminPinFromComune() {
  const val = document.getElementById("comune-admin-pin-input")?.value || "";
  const ok = await applyAndPersistAdminPin(val);
  if (ok) {
    const inp = document.getElementById("comune-admin-pin-input");
    if (inp) inp.value = "";
  }
}

async function generateRandomAdminPinFromComune() {
  const rnd = String(Math.floor(1000 + Math.random() * 9000));
  const inp = document.getElementById("comune-admin-pin-input");
  if (inp) inp.value = rnd;
  await applyAndPersistAdminPin(rnd);
}

function startAdminPinListeners() {
  if (firebaseReady && db) {
    db.collection("config").doc("comune").onSnapshot((doc) => {
      if (!doc.exists) return;
      const pin = sanitizeDriverPin(doc.data()?.pin);
      if (pin && pin !== COMUNE_PIN) {
        COMUNE_PIN = pin;
        
        syncAdminPinUI();
      }
    }, () => {});
  }
  if (rtdb) {
    rtdb.ref("scuolabus/config/adminPin").on("value", (snap) => {
      const pin = sanitizeDriverPin(snap.val());
      if (pin && pin !== COMUNE_PIN) {
        COMUNE_PIN = pin;
        
        syncAdminPinUI();
      }
    }, () => {});
  }
}

async function resetAdminPinEverywhere() {
  COMUNE_PIN = "";
  try {
    localStorage.removeItem(ADMIN_PIN_STORAGE_KEY);
  } catch (_) {}
  if (firebaseReady && db) {
    try {
      await db.collection("config").doc("comune").set({ pin: "", updatedAt: new Date().toISOString() }, { merge: true });
    } catch (_) {}
  }
  if (rtdb) {
    try {
      await rtdb.ref("scuolabus/config/adminPin").remove();
    } catch (_) {}
  }
}

function unlockComune() {
  loadAdminPinLocal();
  if (!COMUNE_PIN) COMUNE_PIN = "8492";
  const pinInput = document.getElementById("comune-pin");
  const entered = (pinInput?.value || "").trim();
  if (entered && entered !== COMUNE_PIN) {
    COMUNE_PIN = entered;
    
  }
  state.comuneUnlocked = true;
  syncAdminPinUI();
  document.getElementById("comune-lock")?.classList.add("hidden");
  document.getElementById("comune-panel")?.classList.remove("hidden");
  renderComuneViews();
} async function setCorsa(corsaVal) { await persistCorsa(corsaVal); } async function resetPresenze() { if (!confirm("Azzerare tutte le timbrature e le variazioni fermata di oggi?")) return; state.students = state.students.map((st) => ({ ...st, status: "in_attesa", altStopId: null, altNote: "", lastUpdate: nowTime() })); try { localStorage.removeItem(RUN_MEMORY_STORAGE_KEY); } catch (_) {}
saveLocalFallback(); renderAll(); if (firebaseReady && db) { try { const batch = db.batch(); state.students.forEach((st) => { const ref = db.collection("alunni").doc(st.code); batch.set( ref, { status: "in_attesa", altStopId: null, altNote: "", lastUpdate: st.lastUpdate }, { merge: true } ); }); await batch.commit(); } catch (err) { handleFirestoreError(err, "resetPresenze"); } } } function generateNextStudentCode() { let maxNum = 0; state.students.forEach((s) => { const match = /^ME-(\d+)$/i.exec(s.code || ""); if (match) { const n = parseInt(match[1], 10); if (n > maxNum) maxNum = n; } }); return `ME-${String(maxNum + 1).padStart(3, "0")}`; } async function addStudent() {
  const name = document.getElementById("new-st-name")?.value.trim() || "";
  const school = document.getElementById("new-st-school")?.value.trim() || "Scuola Marano Equo";
  const defaultStopId = document.getElementById("new-st-stop")?.value || (state.stops[0]?.id ?? "stop-1");
  const phone = document.getElementById("new-st-phone")?.value.trim() || "";
  if (!name) {
    alert("Inserisci Nome e Cognome dell'alunno.");
    return;
  }
  const code = generateNextStudentCode();
  const existingPayloads = state.students.flatMap((s) => [s.code, s.qrPayload]);
  const qrPayload = generateRandomUniqueQrCode(existingPayloads);
  const parentPin = generateRandomParentPin();
  const newStudent = { id: code, code, qrPayload, parentPin, name, school, defaultStopId, phone, status: "in_attesa", lastUpdate: "-", altStopId: null, altNote: "" };
  state.students.push(newStudent);
  saveLocalFallback();
  renderAll();
  document.getElementById("new-st-name").value = "";
  document.getElementById("new-st-school").value = "";
  document.getElementById("new-st-phone").value = "";
  if (firebaseReady && db) {
    await db.collection("alunni").doc(code).set(newStudent);
  }
}

async function regenerateStudentQR(code) {
  const student = getStudentByCode(code);
  if (!student) return;
  const existingPayloads = state.students
    .filter((s) => s.code !== student.code)
    .flatMap((s) => [s.code, s.qrPayload]);
  const nextQr = generateRandomUniqueQrCode(existingPayloads);
  await persistStudentUpdate(student.code, { qrPayload: nextQr, lastUpdate: nowTime() });
}

async function regenerateStudentPin(code) {
  const student = getStudentByCode(code);
  if (!student) return;
  const nextPin = generateRandomParentPin();
  await persistStudentUpdate(student.code, { parentPin: nextPin, lastUpdate: nowTime() });
} const MARANO_KNOWN_STREETS = [
  { label: "Piazza Vittorio Emanuele, Marano Equo", lat: 41.994200, lng: 13.016500 },
  { label: "Via Roma, Marano Equo", lat: 41.995800, lng: 13.014800 },
  { label: "Località Colle / Fontana, Marano Equo", lat: 41.997400, lng: 13.019200 },
  { label: "Plesso Scolastico / Via della Scuola, Marano Equo", lat: 41.993100, lng: 13.018400 },
  { label: "Via Sublacense, Marano Equo", lat: 41.991800, lng: 13.014200 },
  { label: "Via Nazionale, Marano Equo", lat: 41.993600, lng: 13.015600 },
  { label: "Via San Rocco, Marano Equo", lat: 41.995100, lng: 13.017600 },
  { label: "Via Margherita, Marano Equo", lat: 41.994600, lng: 13.016900 },
  { label: "Via Anticoli Corrado, Marano Equo", lat: 41.994900, lng: 13.015900 },
  { label: "Via dei Bastioni, Marano Equo", lat: 41.994400, lng: 13.015400 },
  { label: "Via Camillo Cavour, Marano Equo", lat: 41.994700, lng: 13.016200 },
  { label: "Via Cesare Battisti, Marano Equo", lat: 41.995300, lng: 13.016100 },
  { label: "Via Garibaldi, Marano Equo", lat: 41.995100, lng: 13.015200 },
  { label: "Via Giacomo Matteotti, Marano Equo", lat: 41.994500, lng: 13.017300 },
  { label: "Via Giovanni XXIII, Marano Equo", lat: 41.996200, lng: 13.017100 },
  { label: "Via Guglielmo Marconi, Marano Equo", lat: 41.993800, lng: 13.016800 },
  { label: "Via della Libertà, Marano Equo", lat: 41.994100, lng: 13.017800 },
  { label: "Via del Mulino, Marano Equo", lat: 41.992700, lng: 13.015100 },
  { label: "Via della Pace, Marano Equo", lat: 41.996500, lng: 13.015800 },
  { label: "Via della Resistenza, Marano Equo", lat: 41.993400, lng: 13.017400 },
  { label: "Via San Biagio, Marano Equo", lat: 41.994800, lng: 13.014600 },
  { label: "Via San Francesco, Marano Equo", lat: 41.995600, lng: 13.018200 },
  { label: "Via Santa Maria, Marano Equo", lat: 41.994300, lng: 13.015900 },
  { label: "Via della Sorgente, Marano Equo", lat: 41.997900, lng: 13.017500 },
  { label: "Via della Stazione, Marano Equo", lat: 41.992200, lng: 13.016300 },
  { label: "Via Umberto I, Marano Equo", lat: 41.994600, lng: 13.015700 },
  { label: "Via Valle dell'Aniene, Marano Equo", lat: 41.992400, lng: 13.013800 },
  { label: "Via della Vecchia, Marano Equo", lat: 41.996800, lng: 13.018500 },
  { label: "Via Vittorio Veneto, Marano Equo", lat: 41.995200, lng: 13.016800 },
  { label: "Piazza della Chiesa, Marano Equo", lat: 41.994500, lng: 13.016100 },
  { label: "Piazza San Rocco, Marano Equo", lat: 41.995000, lng: 13.017500 },
  { label: "Vicolo del Castello, Marano Equo", lat: 41.994400, lng: 13.015500 },
  { label: "Vicolo Stretto, Marano Equo", lat: 41.994700, lng: 13.015300 },
  { label: "Strada Provinciale SP 43/a, Marano Equo", lat: 41.993500, lng: 13.012900 },
  { label: "Strada Provinciale SP 43/b Marano Sorgenti, Marano Equo", lat: 41.998500, lng: 13.018900 },
  { label: "Località Casali, Marano Equo", lat: 41.996900, lng: 13.012600 },
  { label: "Località Colle Rotondo, Marano Equo", lat: 41.998200, lng: 13.020400 },
  { label: "Località Fontanelle, Marano Equo", lat: 41.996100, lng: 13.020100 },
  { label: "Località Prato, Marano Equo", lat: 41.991400, lng: 13.017200 },
  { label: "Località Vallone, Marano Equo", lat: 41.992900, lng: 13.019600 }
];

function setGeocodeFeedback(msg, type = "info") {
  const el = document.getElementById("geocode-feedback");
  if (!el) return;
  el.textContent = msg;
  if (type === "error") {
    el.className = "text-xs font-medium rounded-lg px-2.5 py-1.5 bg-rose-50 text-rose-700 border border-rose-200";
  } else if (type === "success") {
    el.className = "text-xs font-medium rounded-lg px-2.5 py-1.5 bg-emerald-50 text-emerald-800 border border-emerald-200";
  } else {
    el.className = "text-xs font-medium rounded-lg px-2.5 py-1.5 bg-amber-50 text-amber-900 border border-amber-200";
  }
  el.classList.remove("hidden");
}

function applyGeocodedCandidate(lat, lng, displayLabel) {
  const latEl = document.getElementById("new-stop-lat");
  const lngEl = document.getElementById("new-stop-lng");
  const box = document.getElementById("geocode-results-box");
  if (latEl) latEl.value = Number(lat).toFixed(6);
  if (lngEl) lngEl.value = Number(lng).toFixed(6);
  if (box) box.classList.add("hidden");
  setGeocodeFeedback(`Coordinate impostate per "${displayLabel}" (${Number(lat).toFixed(5)}, ${Number(lng).toFixed(5)}).`, "success");
}

async function lookupStopCoordsByStreet(silentSingle = false) {
  const rawQuery = document.getElementById("new-stop-name")?.value.trim() || "";
  const btn = document.getElementById("btn-geocode-stop");
  const resultsBox = document.getElementById("geocode-results-box");
  if (!rawQuery) {
    if (!silentSingle) setGeocodeFeedback("Scrivi prima il nome della via o della piazza da cercare.", "error");
    return false;
  }
  if (btn) {
    btn.disabled = true;
    btn.textContent = "⏳ Cerco...";
  }
  if (resultsBox) {
    resultsBox.classList.add("hidden");
    resultsBox.innerHTML = "";
  }
  setGeocodeFeedback(`Ricerca coordinate per "${rawQuery}" a Marano Equo...`, "info");

  const norm = rawQuery.toLowerCase();
  const localMatches = MARANO_KNOWN_STREETS.filter((item) => item.label.toLowerCase().includes(norm));
  let candidates = localMatches.map((m) => ({
    label: m.label,
    lat: m.lat,
    lng: m.lng,
    source: "Archivio Locale"
  }));

  try {
    const queryWithTown = norm.includes("marano equo") ? rawQuery : `${rawQuery}, Marano Equo, Roma, Italia`;
    const url = `https://nominatim.openstreetmap.org/search?format=jsonv2&limit=5&countrycodes=it&q=${encodeURIComponent(queryWithTown)}`;
    const resp = await fetch(url, { headers: { Accept: "application/json" } });
    if (resp.ok) {
      const data = await resp.json();
      if (Array.isArray(data)) {
        data.forEach((item) => {
          const lat = parseFloat(item.lat);
          const lng = parseFloat(item.lon);
          if (!Number.isNaN(lat) && !Number.isNaN(lng)) {
            candidates.push({
              label: item.display_name,
              lat,
              lng,
              source: "OpenStreetMap"
            });
          }
        });
      }
    }
  } catch (err) {
    console.warn("Ricerca Nominatim non disponibile, uso archivio locale:", err);
  } finally {
    if (btn) {
      btn.disabled = false;
      btn.textContent = "🔍 Cerca Via";
    }
  }

  if (candidates.length === 0) {
    setGeocodeFeedback("Nessuna via trovata automaticamente. Prova con un nome più semplice (es. 'Via Roma') oppure inserisci latitudine e longitudine manualmente.", "error");
    return false;
  }

  const first = candidates[0];
  applyGeocodedCandidate(first.lat, first.lng, first.label);

  if (candidates.length > 1 && resultsBox && !silentSingle) {
    resultsBox.innerHTML = `<div class="font-semibold text-slate-700 mb-1">Altri risultati trovati (clicca per scegliere):</div>` +
      candidates
        .slice(0, 4)
        .map((c) => {
          const safeLabel = String(c.label || "").replace(/"/g, "&quot;");
          return `<button type="button" data-lat="${c.lat}" data-lng="${c.lng}" data-label="${safeLabel}" onclick="applyGeocodedCandidate(Number(this.dataset.lat), Number(this.dataset.lng), this.dataset.label)" class="w-full text-left bg-white hover:bg-emerald-50 border border-slate-200 rounded-lg px-2.5 py-1.5 transition flex items-center justify-between gap-2">
            <span class="truncate text-slate-800">${c.label}</span>
            <span class="text-[10px] font-mono text-slate-500 shrink-0">${c.lat.toFixed(4)}, ${c.lng.toFixed(4)}</span>
          </button>`;
        })
        .join("");
    resultsBox.classList.remove("hidden");
  }
  return true;
}

async function addStop() {
  const name = document.getElementById("new-stop-name")?.value.trim() || "";
  let lat = parseFloat(document.getElementById("new-stop-lat")?.value || "");
  let lng = parseFloat(document.getElementById("new-stop-lng")?.value || "");
  const time = document.getElementById("new-stop-time")?.value || "07:45";
  if (!name) {
    alert("Inserisci il nome della via o della fermata.");
    return;
  }
  if (Number.isNaN(lat) || Number.isNaN(lng)) {
    await lookupStopCoordsByStreet(true);
    lat = parseFloat(document.getElementById("new-stop-lat")?.value || "");
    lng = parseFloat(document.getElementById("new-stop-lng")?.value || "");
    if (Number.isNaN(lat) || Number.isNaN(lng)) {
      const offsetIdx = state.stops.length % 8;
      const fallback = MARANO_KNOWN_STREETS[offsetIdx] || { lat: 41.9942, lng: 13.0165 };
      const jitter = (state.stops.length % 5) * 0.0003;
      lat = Number((fallback.lat + jitter).toFixed(6));
      lng = Number((fallback.lng - jitter).toFixed(6));
      setGeocodeFeedback(`Coordinate stimate su Marano Equo (${lat}, ${lng}) per "${name}".`, "info");
    }
  }
  const id = `stop-${Date.now()}`;
  const newStop = { id, name, lat, lng, time };
  state.stops.push(newStop);
  saveLocalFallback();
  renderStopSelects();
  renderComuneViews();
  updateMapAndETA();
  document.getElementById("new-stop-name").value = "";
  document.getElementById("new-stop-lat").value = "";
  document.getElementById("new-stop-lng").value = "";
  const box = document.getElementById("geocode-results-box");
  if (box) box.classList.add("hidden");
  setGeocodeFeedback(`Fermata "${name}" salvata nel percorso.`, "success");
  if (firebaseReady && db) {
    try { await db.collection("fermate").doc(id).set(newStop); } catch (err) { handleFirestoreError(err, "addStop"); }
  }
} function renderComuneViews() { if (!state.comuneUnlocked) return; syncAdminPinUI(); syncDriverPinUI(); const altBox = document.getElementById("comune-alt-stops-box"); const altList = document.getElementById("comune-alt-stops-list"); const variations = state.students.filter((s) => Boolean(s.altStopId)); if (altBox && altList) { if (variations.length === 0) { altBox.classList.add("hidden"); altList.innerHTML = ""; } else { altBox.classList.remove("hidden"); altList.innerHTML = variations .map((st) => { const orig = getStopById(st.defaultStopId); const dest = getStopById(st.altStopId); return `<div class="bg-white border border-amber-200 rounded-lg px-3 py-2">
<strong>${st.code} – ${st.name}</strong>: da <em>${orig ? orig.name : "-"}</em> a <strong>${dest ? dest.name : "-"}</strong>${st.altNote ? ` (${st.altNote})` : ""}</div>`; }) .join(""); } } const printArea = document.getElementById("print-area"); if (!printArea) return; printArea.innerHTML = ""; state.students.forEach((st) => { const stop = getStopById(st.defaultStopId); const card = document.createElement("div"); card.className = "qr-card border border-slate-200 rounded-xl p-4 flex items-center justify-between gap-3 bg-slate-50/50"; const qrVal = getStudentQrPayload(st);
const pinVal = getStudentParentPin(st);
card.innerHTML = ` <div class="space-y-1 min-w-0">
<div class="flex items-center gap-1.5 flex-wrap">
<span class="inline-block text-[11px] font-mono font-bold bg-amber-100 text-amber-900 px-2 py-0.5 rounded">${st.code}</span>
<span class="inline-block text-[10px] font-mono bg-emerald-100 text-emerald-950 font-bold px-1.5 py-0.5 rounded" title="PIN genitore assegnato dall'amministratore">PIN: ${pinVal}</span>
<span class="inline-block text-[10px] font-mono bg-slate-100 text-slate-700 px-1.5 py-0.5 rounded truncate" title="Codice QR univoco">${qrVal}</span>
</div>
<div class="font-bold text-slate-900 text-sm truncate">${st.name}</div>
<div class="text-xs text-slate-500 truncate">${st.school || ""}</div>
<div class="text-xs text-slate-600 truncate">Fermata: ${stop ? stop.name : "-"}</div>
<div class="flex items-center gap-3 flex-wrap pt-0.5">
<button type="button" onclick="regenerateStudentQR('${st.code}')" class="text-[11px] font-semibold text-amber-900 hover:underline">🎲 Nuovo QR</button>
<button type="button" onclick="regenerateStudentPin('${st.code}')" class="text-[11px] font-semibold text-emerald-900 hover:underline">🔑 Nuovo PIN</button>
</div>
</div>
<div id="qr-card-${st.code}" class="bg-white p-1.5 rounded-lg border border-slate-200 shrink-0">
</div> `; printArea.appendChild(card); const qrTarget = card.querySelector(`#qr-card-${st.code}`); if (qrTarget && typeof QRCode !== "undefined") { new QRCode(qrTarget, { text: qrVal, width: 76, height: 76, correctLevel: QRCode.CorrectLevel.M }); } }); } function exportProjectBackupJSON() { const payload = { exportedAt: new Date().toISOString(), comune: "Marano Equo", corsa: state.corsa, bus: state.bus, stops: state.stops, students: state.students }; const blob = new Blob([JSON.stringify(payload, null, 2)], { type: "application/json" }); const url = URL.createObjectURL(blob); const a = document.createElement("a"); a.href = url; a.download = `scuolabus-marano-equo-${new Date().toISOString().slice(0, 10)}.json`; document.body.appendChild(a); a.click(); document.body.removeChild(a); URL.revokeObjectURL(url); } async function resetLocalCache() {
  if (!confirm("Svuotare eventuali dati residui del browser e riallineare con Firebase?")) return;
  try {
    localStorage.removeItem(LOCAL_STORAGE_KEY);
    localStorage.removeItem(FB_CUSTOM_CFG_KEY);
    localStorage.removeItem(ADMIN_PIN_STORAGE_KEY);
    localStorage.removeItem(DRIVER_PIN_STORAGE_KEY);
  } catch (_) {}
  await ensureFirebaseAlive(true);
  if (firebaseReady && db) {
    await seedFirestoreIfEmpty();
  }
  renderAll();
  updateMapAndETA();
} </script>
</body>
</html>
