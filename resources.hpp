#pragma once
#include <raylib.h>
#include <string>
#include <unordered_map>

class ResourceManager {
public:
    static std::unordered_map<std::string, Texture2D> textures;
    static std::unordered_map<std::string, Music> musicStreams;

    static Texture2D GetTexture(const std::string& path, bool pointFilter = false) {
        auto it = textures.find(path);
        if (it != textures.end()) {
            return it->second;
        }
        Texture2D tex = LoadTexture(path.c_str());
        if (pointFilter && tex.id > 0) {
            SetTextureFilter(tex, TEXTURE_FILTER_POINT);
        }
        textures[path] = tex;
        return tex;
    }

    static Texture2D RegisterTexture(const std::string& key, Texture2D tex) {
        auto it = textures.find(key);
        if (it != textures.end() && it->second.id > 0) {
            UnloadTexture(it->second);
        }
        textures[key] = tex;
        return tex;
    }

    static Music& GetMusic(const std::string& path, bool looping = true) {
        auto it = musicStreams.find(path);
        if (it != musicStreams.end()) {
            return it->second;
        }
        Music m = LoadMusicStream(path.c_str());
        m.looping = looping;
        musicStreams[path] = m;
        return musicStreams[path];
    }

    static void UnloadAll() {
        for (auto& pair : textures) {
            if (pair.second.id > 0) {
                UnloadTexture(pair.second);
            }
        }
        textures.clear();

        for (auto& pair : musicStreams) {
            UnloadMusicStream(pair.second);
        }
        musicStreams.clear();
    }
};

inline std::unordered_map<std::string, Texture2D> ResourceManager::textures;
inline std::unordered_map<std::string, Music> ResourceManager::musicStreams;