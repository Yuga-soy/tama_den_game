#include "Scanner.h"

Scanner::Scanner(String fileName) {
  _logFileName = fileName;
  _isFsReady = false;
}

void Scanner::init() {
  // Wi-Fiをステーションモード（子機）として初期化し、未接続状態にしておく
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // LittleFS（ファイルシステム）の初期化
  if (LittleFS.begin()) {
    _isFsReady = true;
    Serial.println("LittleFS initialized successfully.");
  } else {
    Serial.println("LittleFS initialization failed!");
  }
}

void Scanner::scanAndLog() {
  if (!_isFsReady) return;

  Serial.println("Starting Wi-Fi Scan...");
  int n = WiFi.scanNetworks();
  
  if (n == 0) {
    Serial.println("No networks found.");
    return;
  }

  // 追記モード("a" = append)でファイルを開く
  File logFile = LittleFS.open(_logFileName, "a");
  if (!logFile) {
    Serial.println("Failed to open log file for appending");
    return;
  }

  int newLogCount = 0;
  for (int i = 0; i < n; ++i) {
    String currentSSID = WiFi.SSID(i);
    
    // 有効なSSIDであり、かつまだ記録されていない場合のみ追記
    if (isValidSSID(currentSSID) && !isAlreadyLogged(currentSSID)) {
      logFile.println(currentSSID); // 1行ずつ書き込む
      newLogCount++;
      Serial.println("New SSID Logged: " + currentSSID);
    }
  }
  
  logFile.close();
  Serial.printf("Scan complete. %d new SSIDs logged.\n", newLogCount);
}

int Scanner::getLoggedCount() {
  if (!_isFsReady || !LittleFS.exists(_logFileName)) return 0;

  File logFile = LittleFS.open(_logFileName, "r");
  if (!logFile) return 0;

  int count = 0;
  // ファイルを1行ずつ読み込んで行数を数える
  while (logFile.available()) {
    String line = logFile.readStringUntil('\n');
    if (line.length() > 0) count++;
  }
  
  logFile.close();
  return count;
}

void Scanner::clearLog() {
  if (_isFsReady && LittleFS.exists(_logFileName)) {
    LittleFS.remove(_logFileName);
    Serial.println("SSID log cleared.");
  }
}

void Scanner::printLoggedSSIDs() {
  if (!_isFsReady || !LittleFS.exists(_logFileName)) {
    Serial.println("No SSID log found.");
    return;
  }

  File logFile = LittleFS.open(_logFileName, "r");
  Serial.println("--- Logged SSIDs ---");
  while (logFile.available()) {
    String line = logFile.readStringUntil('\n');
    line.trim(); // 余分な改行コードを削除
    if (line.length() > 0) {
      Serial.println(line);
    }
  }
  Serial.println("--------------------");
  logFile.close();
}

bool Scanner::isAlreadyLogged(String targetSSID) {
  if (!LittleFS.exists(_logFileName)) return false;

  File logFile = LittleFS.open(_logFileName, "r");
  if (!logFile) return false;

  bool found = false;
  while (logFile.available()) {
    String line = logFile.readStringUntil('\n');
    line.trim();
    if (line == targetSSID) {
      found = true;
      break;
    }
  }
  logFile.close();
  return found;
}

bool Scanner::isValidSSID(String ssid) {
  // 空白のSSIDや、隠蔽されたSSIDを弾く
  if (ssid.length() == 0) return false;
  
  // 例：特定のありふれたSSIDを弾きたい場合はここに条件を追加
  // if (ssid.startsWith("iPhone")) return false;
  
  return true;
}