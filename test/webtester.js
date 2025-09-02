let stats = {
	totalRequests: 0,
	successfulRequests: 0,
	totalResponseTime: 0
};

let currentPostType = 'json';
let selectedFile = null;

const allMethods = ['GET', 'POST', 'DELETE'];

function addResult(method, url, status, responseTime, details, isAllowed = null) {
	const resultsList = document.getElementById('resultsList');
	const resultItem = document.createElement('div');
	resultItem.className = 'result-item';

	const timestamp = new Date().toLocaleTimeString();

	let statusClass = 'status-success';
	if (status === 'ERROR' || (typeof status === 'number' && status >= 400))
		statusClass = 'status-error';
	else if (typeof status === 'number' && status >= 300)
		statusClass = 'status-warning';

	let warningHtml = '';
	if (isAllowed !== null) {
		let isSuccess = false;
		if (status === 'ERROR') {
			isSuccess = false;
		} else if (typeof status === 'number') {
			if (isAllowed)
				isSuccess = status >= 200 && status < 400;
			else
				isSuccess = status >= 400 && status < 500;
		}
		if (!isSuccess)
			warningHtml = `<div class="result-warning" style="color: orange; font-weight: bold;">⚠️ Résultat inattendu par rapport à la prédiction</div>`;
		else
			warningHtml = `<div class="result-success" style="color: green; font-weight: bold;">✔️ Résultat conforme à la prédiction</div>`;
	}

	resultItem.innerHTML = `
        <div class="result-header">
            <div class="result-method">${method}</div>
            <div class="result-status ${statusClass}">${status}</div>
            <div class="result-time">${responseTime}ms</div>
            <div style="font-size: 0.8rem; color: #666;">${timestamp}</div>
        </div>
        <div class="result-url">${url}</div>
        ${details ? `<div class="result-details">${details}</div>` : ''}
        ${warningHtml}
    `;

	resultsList.insertBefore(resultItem, resultsList.firstChild);
	showResults();
}

async function makeRequest(method, url, options = {}) {
	const startTime = performance.now();
	stats.totalRequests++;

	try {
		const response = await fetch(url, {
			method,
			...options
		});

		const endTime = performance.now();
		const responseTime = Math.round(endTime - startTime);
		stats.totalResponseTime += responseTime;

		const status = response.status;
		const text = await response.text();

		return { status, text, responseTime, error: null, response };
	} catch (error) {
		const endTime = performance.now();
		const responseTime = Math.round(endTime - startTime);
		stats.totalResponseTime += responseTime;

		return Promise.reject({ status: 'ERROR', text: '', responseTime, error, response: null });
	}
}

async function testRoute(route) {
	let url = route.url;
	const allowedMethods = route.allowedMethods;
	const isCGI = route.isCGI || false;
	const errorPages = route.errorPages || {};
	const errorTestUrl = route.errorTestUrl || url + '/nonexistentfile';

	for (const method of allMethods) {
		let currentUrl = url;
		let isAllowed = allowedMethods.includes(method);

		if (method === "POST")
			currentUrl += "/newfile";

		const res = await makeRequest(method, currentUrl, null);

		let success = false;
		if (isAllowed === null)
			success = (typeof res.status === 'number') ? (res.status >= 200 && res.status < 400) : false;
		else
			success = isAllowed ? (res.status >= 200 && res.status < 400) : (res.status >= 400 && res.status < 500);

		if (success) stats.successfulRequests++;

		addResult(method, currentUrl, res.status, res.responseTime, res.text.substring(0, 200), isAllowed);

		if (isCGI && isAllowed && success && res.text) {
			let cgiSuccess = res.text.includes('CGI_OK');
			addResult(method, currentUrl, 'CGI', 0, cgiSuccess ? 'CGI OK ✅' : 'CGI KO ❌', cgiSuccess);
		}
	}

	for (const [code, errorPageData] of Object.entries(errorPages)) {
		const codeInt = parseInt(code);
		const testUrl = errorPageData.testUrl || errorTestUrl;
		const expectedContent = errorPageData.expectedContent || 'Contenu attendu dans page d’erreur';

		const { response, text } = await makeRequest('GET', testUrl, {}, false);

		const contentOK = response && response.status === codeInt && text.includes(expectedContent);
		const message = contentOK
			? `Page d’erreur ${code} OK ✅`
			: `Page d’erreur ${code} KO ❌, reçu status ${response?.status}`;

		addResult('GET', testUrl, response?.status || 'ERROR', 0, message, contentOK);
	}
	updateStats();
}

async function testAllRoutes(serverIndex) {
	const server = parsedServers[serverIndex];
	const routes = buildRouteListFromServers(server);
	showLoading();

	for (const route of routes) {
		console.log(`\n--- Test de la route ${route.url} ---`);
		await testRoute(route);
	}
	hideLoading();
}

function updateStats() {
	document.getElementById('totalRequests').textContent = stats.totalRequests;
	const successRate = stats.totalRequests > 0 ? Math.round((stats.successfulRequests / stats.totalRequests) * 100) : 100;
	document.getElementById('successRate').textContent = successRate + '%';
	const avgResponse = stats.totalRequests > 0 ? Math.round(stats.totalResponseTime / stats.totalRequests) : 0;
	document.getElementById('avgResponse').textContent = avgResponse + 'ms';
}

function showLoading() {
	document.getElementById('loading').style.display = 'block';
}

function hideLoading() {
	document.getElementById('loading').style.display = 'none';
}

function showResults() {
	document.getElementById('results').style.display = 'block';
}

let parsedServers = [];

function buildRouteListFromServers(server) {
	const routes = [];

	const host = server.host || 'localhost';
	const port = server.port;
	for (const loc of server.locations) {
		const url = `http://${host}:${port}${loc.path}`;
		routes.push({
			url,
			allowedMethods: loc.methods || ['GET'],
			isCGI: loc.cgi || false,
			redirection: loc.redirect || null,
			errorPages: server.error_pages || {}
		});
	}
	return routes;
}

function resetStatsAndResults() {
	stats = { totalRequests: 0, successfulRequests: 0, totalResponseTime: 0 };
	updateStats();
	document.getElementById('resultsList').innerHTML = '';
	document.getElementById('results').style.display = 'none';
}

function displayServers(servers) {
	const serversList = document.getElementById('serversList');
	const serversContainer = serversList;

	const title = serversContainer.querySelector('h3');
	serversContainer.innerHTML = '';
	if (title) serversContainer.appendChild(title);

	servers.forEach((server, index) => {
		const serverDiv = document.createElement('div');
		serverDiv.className = 'server-item';
		serverDiv.onclick = () => testAllRoutes(index);

		const routes = server.locations.map(loc =>
			`${loc.path} (${loc.methods.join(', ')})`
		).join(', ') || 'Aucune route définie';

		serverDiv.innerHTML = `
                    <div class="server-port">Port ${server.port}</div>
                    <div class="server-routes">Routes: ${routes}</div>
                    <div class="server-routes">Host: ${server.host}</div>
                    ${server.server_names.length > 0 ?
				`<div class="server-routes">Names: ${server.server_names.join(', ')}</div>` : ''}
                    <button class="quick-test-btn" onclick="event.stopPropagation(); testAllRoutes(${index})">
                        🚀 Test rapide
                    </button>
                `;

		serversContainer.appendChild(serverDiv);
	});

	serversList.style.display = 'grid';
}


function handleConfigSelect(input) {
	const file = input.files[0];
	if (file) {
		document.getElementById('configFileName').textContent = `📄 ${file.name}`;
		readConfigFile(file);
	}
}

function handleConfigDragOver(e) {
	e.preventDefault();
	e.target.closest('.config-upload').classList.add('dragover');
}

function handleConfigDragLeave(e) {
	e.target.closest('.config-upload').classList.remove('dragover');
}

function handleConfigDrop(e) {
	e.preventDefault();
	const upload = e.target.closest('.config-upload');
	upload.classList.remove('dragover');

	const file = e.dataTransfer.files[0];
	if (file) {
		document.getElementById('configFileName').textContent = `📄 ${file.name}`;
		readConfigFile(file);
	}
}

function readConfigFile(file) {
	const reader = new FileReader();
	reader.onload = function (e) {
		try {
			parsedServers = parseWebservConfig(e.target.result);
			if (parsedServers.length > 0) {
				displayServers(parsedServers);
				document.getElementById('serverStatus').textContent = `🎯 ${parsedServers.length} serveur(s) détecté(s)`;
			} else
				alert('Aucun serveur trouvé dans le fichier de configuration');
		} catch (error) {
			console.error('Erreur parsing config:', error);
			alert('Erreur lors de la lecture du fichier de configuration');
		}
	};
	reader.readAsText(file);
}

function parseWebservConfig(configText) {
	const servers = [];
	const lines = configText.split('\n');
	let currentServer = null;
	let inServerBlock = false;
	let inLocationBlock = false;
	let currentLocation = null;
	let braceLevel = 0;

	for (let line of lines) {
		line = line.trim();
		if (!line || line.startsWith('#')) continue;

		const openBraces = (line.match(/{/g) || []).length;
		const closeBraces = (line.match(/}/g) || []).length;
		braceLevel += openBraces - closeBraces;

		if (line.startsWith('server') && line.includes('{')) {
			inServerBlock = true;
			currentServer = {
				port: null,
				host: 'localhost',
				server_names: [],
				error_pages: {},
				locations: []
			};
		} else if (inServerBlock && braceLevel === 0) {
			if (currentServer && currentServer.port)
				servers.push(currentServer);
			inServerBlock = false;
			currentServer = null;
		} else if (line.startsWith('location') && line.includes('{')) {
			inLocationBlock = true;
			const locationMatch = line.match(/location\s+([^\s{]+)/);
			currentLocation = {
				path: locationMatch ? locationMatch[1] : '/',
				methods: ['GET'],
				root: null,
				index: null,
				autoindex: false,
				cgi: false,
				redirect: null,
				cgi_pass: null
			};
		} else if (inLocationBlock && braceLevel === 1) {
			if (currentLocation)
				currentServer.locations.push(currentLocation);
			inLocationBlock = false;
			currentLocation = null;
		}

		if (inServerBlock && !inLocationBlock) {
			if (line.startsWith('listen')) {
				const portMatch = line.match(/listen\s+(\d+)/);
				if (portMatch) currentServer.port = parseInt(portMatch[1]);
			} else if (line.startsWith('host')) {
				const hostMatch = line.match(/host\s+([^;]+);?/);
				if (hostMatch) currentServer.host = hostMatch[1];
			} else if (line.startsWith('server_name')) {
				const nameMatch = line.match(/server_name\s+(.+);/);
				if (nameMatch)
					currentServer.server_names = nameMatch[1].split(/\s+/);
			} else if (line.startsWith('error_page')) {
				const errorMatch = line.match(/error_page\s+(\d+)\s+(.+);/);
				if (errorMatch)
					currentServer.error_pages[errorMatch[1]] = errorMatch[2];
			}
		} else if (inLocationBlock && currentLocation) {
			if (line.startsWith('root')) {
				const rootMatch = line.match(/root\s+(.+);/);
				if (rootMatch) currentLocation.root = rootMatch[1];
			} else if (line.startsWith('index')) {
				const indexMatch = line.match(/index\s+(.+);/);
				if (indexMatch) currentLocation.index = indexMatch[1];
			} else if (line.startsWith('autoindex')) {
				currentLocation.autoindex = line.includes('on');
			} else if (line.startsWith('allowed_methods')) {
				const methodsMatch = line.match(/allowed_methods\s+(.+);/);
				if (methodsMatch)
					currentLocation.methods = methodsMatch[1].split(/\s+/).map(m => m.toUpperCase());
			} else if (line.startsWith('cgi_pass')) {
				const cgiMatch = line.match(/cgi_pass\s+(.+);/);
				if (cgiMatch) {
					currentLocation.cgi = true;
					currentLocation.cgi_pass = cgiMatch[1];
				}
			} else if (line.startsWith('return')) {
				const returnMatch = line.match(/return\s+(\d+)\s+(.+);/);
				if (returnMatch)
					currentLocation.redirect = returnMatch[2];
			}
		}
	}
	return servers;
}

async function testGet() {
	showLoading();
	const url = document.getElementById('getUrl').value;
	const headersText = document.getElementById('getHeaders').value;

	let headers = {};
	if (headersText.trim()) {
		try {
			headers = JSON.parse(headersText);
		} catch (e) {
			alert('Headers JSON invalide');
			hideLoading();
			return;
		}
	}

	try {
		const res = await makeRequest('GET', url, { headers });
		addResult("GET", url, res.status, res.responseTime, res.text.substring(0, 200));
	} catch (error) {
		addResult("GET", url, "ERROR", "infini ");
	}
	updateStats();
	hideLoading();
}

function switchPostType(type) {
	document.querySelectorAll('.method-tab').forEach(tab => tab.classList.remove('active'));
	event.target.classList.add('active');
	document.getElementById('postJsonForm').style.display = type === 'json' ? 'block' : 'none';
	document.getElementById('postFormData').style.display = type === 'form' ? 'block' : 'none';
	document.getElementById('postFileForm').style.display = type === 'file' ? 'block' : 'none';
	currentPostType = type;
}

function handleFileSelect(input) {
	selectedFile = input.files[0];
	if (selectedFile)
		document.getElementById('fileName').textContent = `Fichier sélectionné: ${selectedFile.name}`;
}

async function testPost() {
	showLoading();
	const url = document.getElementById('postUrl').value;
	let options = { method: 'POST' };

	if (currentPostType === 'json') {
		const data = document.getElementById('postData').value;
		options.headers = { 'Content-Type': 'application/json' };
		options.body = data;
	} else if (currentPostType === 'form') {
		const key = document.getElementById('formKey').value;
		const value = document.getElementById('formValue').value;
		const formData = new FormData();
		formData.append(key, value);
		options.body = formData;
	} else if (currentPostType === 'file' && selectedFile) {
		const formData = new FormData();
		formData.append('file', selectedFile);
		options.body = formData;
	}

	try {
		const res = await makeRequest('POST', url, options);
		addResult("POST", url, res.status, res.responseTime, res.text.substring(0, 200));
	} catch (error) {
		addResult("POST", url, "ERROR", "infini ");
	}
	updateStats();
	hideLoading();
}

async function testDelete() {
	showLoading();
	const url = document.getElementById('deleteUrl').value;

	try {
		const res = await makeRequest('DELETE', url);
		addResult("DELETE", url, res.status, res.responseTime, res.text.substring(0, 200));
	} catch (error) {
		addResult("DELETE", url, "ERROR", "infini ");
	}
	updateStats();
	hideLoading();
}

async function testPerformance() {
	showLoading();
	const url = document.getElementById('perfUrl').value;
	const count = parseInt(document.getElementById('perfCount').value);

	const promises = [];
	const startTime = performance.now();

	for (let i = 0; i < count; i++) {
		promises.push(makeRequest('GET', url));
	}

	try {
		await Promise.all(promises);
		const endTime = performance.now();
		const totalTime = Math.round(endTime - startTime);
		addResult('PERF', url, 'OK', totalTime, `${count} requêtes en parallèle`);
	} catch (error) {
		const endTime = performance.now();
		const totalTime = Math.round(endTime - startTime);
		addResult('PERF', url, 'ERROR', totalTime, `${count} requêtes en parallèle`);
	}

	updateStats();
	hideLoading();

}

async function testCGI() {
	showLoading();
	const url = document.getElementById('cgiUrl').value;
	const params = document.getElementById('cgiParams').value;
	const fullUrl = params ? `${url}?${params}` : url;
	try {
		const res = await makeRequest('GET', fullUrl);
		addResult("CGI", fullUrl, res.status, res.responseTime, res.text.substring(0, 200));
	} catch (error) {
		addResult("CGI", url, "ERROR", "infini ");
	}
	updateStats();
	hideLoading();
}

setInterval(() => {
	const status = document.getElementById('serverStatus');
	const messages = ['🚀 Prêt pour les tests', '⚡ Interface active', '🔥 WebServ Tester', '💫 Tests en temps réel'];
	status.textContent = messages[Math.floor(Math.random() * messages.length)];
}, 3000);

const fileUpload = document.querySelector('.file-upload');

fileUpload.addEventListener('dragover', (e) => {
	e.preventDefault();
	fileUpload.classList.add('dragover');
});

fileUpload.addEventListener('dragleave', () => {
	fileUpload.classList.remove('dragover');
});

fileUpload.addEventListener('drop', (e) => {
	e.preventDefault();
	fileUpload.classList.remove('dragover');
	selectedFile = e.dataTransfer.files[0];
	if (selectedFile)
		document.getElementById('fileName').textContent = `Fichier sélectionné: ${selectedFile.name}`;
});