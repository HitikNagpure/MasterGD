#ifndef CMS_MANAGER_H
#define CMS_MANAGER_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

struct Content {
    String title;
    String body;
    String theme;
    String category;
};

class CMSManager {
private:
    static const char* baseUrl;
    
    static String buildUrl(const char* category, const char* theme = nullptr) {
        String url = String(baseUrl) + "random?category=" + category;
        if (theme) {
            url += "&theme=" + String(theme);
        }
        return url;
    }
    
public:
    CMSManager() {}
    
    static Content fetchContent(const char* category, const char* theme = nullptr) {
        Content c;
        if (WiFi.status() != WL_CONNECTED) {
            return c;
        }
        
        String url = buildUrl(category, theme);
        HTTPClient http;
        http.begin(url);
        int httpCode = http.GET();
        
        if (httpCode > 0) {
            String payload = http.getString();
            StaticJsonDocument<1024> doc;
            if (!deserializeJson(doc, payload)) {
                c.title = doc["title"].as<String>();
                c.body = doc["body"].as<String>();
                c.theme = doc["theme"].as<String>();
                c.category = doc["category"].as<String>();
            }
        }
        http.end();
        return c;
    }
    
    // Basic content getters
    static Content getJoke(const char* theme = nullptr) {
        return fetchContent("joke", theme);
    }
    
    static Content getRiddle(const char* theme = nullptr) {
        return fetchContent("riddle", theme);
    }
    
    static Content getNews(const char* theme = nullptr) {
        return fetchContent("news", theme);
    }
    
    // Tech-themed content
    static Content getTechJoke() { return getJoke("tech"); }
    static Content getTechRiddle() { return getRiddle("tech"); }
    static Content getTechNews() { return getNews("tech"); }
    
    // Entertainment content
    static Content getBollywoodJoke() { return getJoke("bollywood"); }
    static Content getBollywoodNews() { return getNews("bollywood"); }
    static Content getHollywoodJoke() { return getJoke("hollywood"); }
    static Content getHollywoodNews() { return getNews("hollywood"); }
    
    // Political content
    static Content getPoliticsNews() { return getNews("politics"); }
    static Content getPoliticsJoke() { return getJoke("politics"); }
    
    // Sports content
    static Content getSportsNews() { return getNews("sports"); }
    static Content getSportsJoke() { return getJoke("sports"); }
    
    // Science content
    static Content getScienceRiddle() { return getRiddle("science"); }
    static Content getScienceNews() { return getNews("science"); }
};

inline const char* CMSManager::baseUrl = "http://172.20.10.2:5000/api/v1/";

#endif
