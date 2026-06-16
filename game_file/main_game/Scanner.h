#ifndef SCANNER_H
#define SCANNER_H

#include <Arduino.h>
#include <WiFi.h>
#include <LittleFS.h>

class Scanner {
  private:
    String _logFileName;
    bool _isFsReady;
    
    // 内部処理用：すでに記録済みのSSIDかチェックする
    bool isAlreadyLogged(String ssid);
    // 内部処理用：記録する価値のあるSSIDかフィルタリングする
    bool isValidSSID(String ssid);

  public:
    Scanner(String fileName);
    void init();
    
    // お散歩モード用：周囲をスキャンして新しいSSIDをファイルに追記する
    void scanAndLog();
    
    // ゲームモード用：記録されたSSIDの総数を取得する
    int getLoggedCount();
    
    // ゲームモード用：記録をすべて消去する（イベント消化後など）
    void clearLog();
    
    // デバッグ・演出用：記録されたSSIDをシリアルに出力する
    void printLoggedSSIDs();
};

#endif