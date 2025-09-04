#ifndef CMS_MANAGER_H
#define CMS_MANAGER_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

struct Content {
    String title;
    String body;
};

class CMSManager {
private:
    static const char* jokeUrl;
    static const char* riddleUrl;
    static const char* newsUrl;
    
public:
    CMSManager() {}
    
    static Content fetchContent(const char* url) {
        Content c;
        if (WiFi.status() != WL_CONNECTED) {
            return c;
        }
        
        HTTPClient http;
        http.begin(url);
        int httpCode = http.GET();
        
        if (httpCode > 0) {
            String payload = http.getString();
            StaticJsonDocument<1024> doc;
            if (!deserializeJson(doc, payload)) {
                c.title = doc["title"].as<String>();
                c.body = doc["body"].as<String>();
            }
        }
        http.end();
        return c;
    }
    
    static Content getJoke() {
        return fetchContent(jokeUrl);
    }
    
    static Content getRiddle() {
        return fetchContent(riddleUrl);
    }
    
    static Content getNews() {
        return fetchContent(newsUrl);
    }
};

inline const char* CMSManager::jokeUrl = "http://172.20.10.2:5000/api/v1/random?category=joke";
inline const char* CMSManager::riddleUrl = "http://172.20.10.2:5000/api/v1/random?category=riddle";
inline const char* CMSManager::newsUrl = "http://172.20.10.2:5000/api/v1/random?category=news";

#endif
