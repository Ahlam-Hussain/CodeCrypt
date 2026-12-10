const express = require('express');
const { spawn } = require('child_process');
const path = require('path');
const fs = require('fs');
const { execSync } = require('child_process');

const app = express();
const PORT = process.env.PORT || 3000;

app.use(express.json());
app.use(express.static(path.join(__dirname )));

// ---------- 1. Auto Compile C++ (Works on Render + Windows) ----------
const isWindows = process.platform === 'win32';
const exeName = isWindows ? 'program.exe' : './program';
const cppFile = path.join(__dirname,'SymSubDict.cpp');
const exePath = path.join(__dirname, isWindows ? 'program.exe' : 'program');

function compileCpp() {
  try {
    if (fs.existsSync(cppFile)) {
      console.log('Compiling program.cpp...');
      // -o program (Linux) or program.exe (Windows)
      execSync(`g++ "${cppFile}" -o "${exePath}"`, { stdio: 'inherit' });
      console.log('C++ compiled successfully!');
    }
  } catch (err) {
    console.log('Compile failed, trying existing exe:', err.message);
  }
}
compileCpp();

// ---------- 2. Function to talk to C++ ----------
function runCpp(input) {
  return new Promise((resolve, reject) => {
    const proc = spawn(exePath, [], { cwd: __dirname });
    let output = '';
    let error = '';

    proc.stdout.on('data', (d) => output += d.toString());
    proc.stderr.on('data', (d) => error += d.toString());

    proc.on('error', (err) => reject(err));
    proc.on('close', () => {
      // Clean C++ output: remove menu / extra lines, keep only result
      // If your C++ prints menu, this will return full output - frontend will show it
      resolve(output.trim() || error.trim() || 'No output from C++');
    });

    // Send input to C++ and close stdin
    proc.stdin.write(input);
    proc.stdin.end();

    // Safety: kill after 5 sec if C++ hangs
    setTimeout(() => { try { proc.kill(); } catch(e){} }, 5000);
  });
}

// IMPORTANT: This is the protocol.
// Your C++ program reads from cin.
// We send:  choice \n data \n
// CHANGE THE NUMBERS BELOW to match YOUR C++ menu:
// 1 = Add, 2 = Encode, 3 = Decode, 4 = Display, 5 = Delete
// If your menu is different, just change these numbers here.

app.post('/api/add', async (req, res) => {
  try {
    const { symbol, code } = req.body;
    const result = await runCpp(`1\n${symbol}\n${code}\n6\n`);
    res.json({ result });
  } catch(e){ res.json({ result: 'Error: ' + e.message }); }
});

app.post('/api/encode', async (req, res) => {
  try {
    const { message } = req.body;
    const result = await runCpp(`2\n${message}\n6\n`);
    res.json({ result });
  } catch(e){ res.json({ result: 'Error: ' + e.message }); }
});

app.post('/api/decode', async (req, res) => {
  try {
    const { codes } = req.body; // array like ["001","1"]
    const codeStr = Array.isArray(codes) ? codes.join(' ') : codes;
    const result = await runCpp(`3\n${codeStr}\n6\n`);
    res.json({ result });
  } catch(e){ res.json({ result: 'Error: ' + e.message }); }
});

app.post('/api/delete', async (req, res) => {
  try {
    const { symbol } = req.body;
    const result = await runCpp(`5\n${symbol}\n6\n`);
    res.json({ result });
  } catch(e){ res.json({ result: 'Error: ' + e.message }); }
});

app.get('/api/display', async (req, res) => {
  try {
    const result = await runCpp(`4\n6\n`);
    res.json({ result });
  } catch(e){ res.json({ result: 'Error: ' + e.message }); }
if (require.main === module) {
  const PORT = process.env.PORT || 3000;
  app.listen(PORT, () => {
    console.log(`Server running on port ${PORT}`);
  });
}
module.exports = app;
