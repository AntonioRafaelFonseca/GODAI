#pragma once

#include <cstdint>          // FIX: Required for uint32_t
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <iostream>

#include "raylib.h"
#include "../../assets/assets.hpp"
#include "../../XML_Parsing/src/pugixml.hpp"

struct CPUCacheSheet
{
    Color* pixels = nullptr;
    int width = 0;
    int height = 0;

    void Load(const Texture2D& tex)
    {
        Image img = LoadImageFromTexture(tex);
        pixels = LoadImageColors(img);
        width = tex.width;
        height = tex.height;
        UnloadImage(img);
    }

    void Unload()
    {
        if (pixels)
        {
            UnloadImageColors(pixels);
            pixels = nullptr;
        }
    }

    Color GetPixel(int x, int y) const
    {
        if (!pixels || x < 0 || x >= width || y < 0 || y >= height) 
            return BLANK;
        return pixels[x + (y * width)];
    }
};

struct MapTile
{
    uint32_t gid = 0;
    bool isSolid = false;
};

struct MapLayer
{
    std::string name;
    int width = 0;
    int height = 0;
    std::vector<MapTile> tiles;
};

class Map
{
private:
    int m_width = 0;
    int m_height = 0;
    int m_tileWidth = 16;
    int m_tileHeight = 16;
    
    std::vector<MapLayer> m_layers;
    std::unordered_map<uint32_t, bool> m_solidTileGids;
    bool m_isLoaded = false;

public:
    Map() = default;
    
    ~Map()
    {
        Unload();
    }

    bool Load(const std::string& filepath) 
    {
        if (m_isLoaded) Unload();

        pugi::xml_document doc;
        pugi::xml_parse_result result = doc.load_file(filepath.c_str());

        if (!result)
        {
            std::cout << "[Map] Error loading XML: " << result.description() << "\n";
            return false;
        }

        pugi::xml_node mapNode = doc.child("map");
        if (!mapNode) return false;

        m_width = mapNode.attribute("width").as_int();
        m_height = mapNode.attribute("height").as_int();
        m_tileWidth = mapNode.attribute("tilewidth").as_int(16);
        m_tileHeight = mapNode.attribute("tileheight").as_int(16);

        // 1. Extract solid tile GIDs from tilesets
        for (pugi::xml_node tileset : mapNode.children("tileset"))
        {
            int firstGid = tileset.attribute("firstgid").as_int(1);

            for (pugi::xml_node tile : tileset.children("tile"))
            {
                int localId = tile.attribute("id").as_int();
                uint32_t globalGid = firstGid + localId;

                pugi::xml_node props = tile.child("properties");
                if (props)
                {
                    for (pugi::xml_node prop : props.children("property"))
                    {
                        std::string propName = prop.attribute("name").as_string();
                        if (propName == "Colision" || propName == "Collision" || propName == "solid")
                        {
                            bool isSolid = prop.attribute("value").as_bool(false) || prop.attribute("value").as_int(0) == 1;
                            m_solidTileGids[globalGid] = isSolid;
                        }
                    }
                }
            }
        }

        // 2. Extract tile layers and CSV tile data
        for (pugi::xml_node layerNode : mapNode.children("layer"))
        {
            MapLayer layer;
            layer.name = layerNode.attribute("name").as_string();
            layer.width = layerNode.attribute("width").as_int(m_width);
            layer.height = layerNode.attribute("height").as_int(m_height);

            pugi::xml_node dataNode = layerNode.child("data");
            std::string encoding = dataNode.attribute("encoding").as_string();

            if (encoding == "csv")
            {
                std::stringstream ss(dataNode.text().as_string());
                std::string token;

                while (std::getline(ss, token, ','))
                {
                    // Clean up whitespace / newlines
                    token.erase(0, token.find_first_not_of(" \n\r\t"));
                    token.erase(token.find_last_not_of(" \n\r\t") + 1);

                    if (!token.empty())
                    {
                        uint32_t gid = static_cast<uint32_t>(std::stoul(token));
                        bool solid = m_solidTileGids.count(gid) ? m_solidTileGids[gid] : false;
                        layer.tiles.push_back(MapTile{ gid, solid });
                    }
                }
            }

            m_layers.push_back(layer);
        }

        m_isLoaded = true;
        return true;
    }

    void Unload()
    {
        m_layers.clear();
        m_solidTileGids.clear();
        m_isLoaded = false;
    }

    void DrawToSoftwareBuffer(CPUCacheSheet& cachedSheet, Camera2D cam)
    {
        if (!m_isLoaded) return;

        int camX = (int)(cam.target.x - cam.offset.x) + 8;
        int camY = (int)(cam.target.y - cam.offset.y) + 8;

        int sheetColumns = cachedSheet.width / m_tileWidth;

        for (const auto& layer : m_layers)
        {
            for (int y = 0; y < layer.height; y++)
            {
                for (int x = 0; x < layer.width; x++)
                {
                    int index = x + (y * layer.width);
                    if (index >= (int)layer.tiles.size()) continue;

                    uint32_t gid = layer.tiles[index].gid;
                    if (gid == 0) continue; // Skip empty tile

                    // Tiled GIDs start at 1
                    uint32_t localId = gid - 1;

                    int sheetTileX = localId % sheetColumns;
                    int sheetTileY = localId / sheetColumns;

                    int sourceX = sheetTileX * m_tileWidth;
                    int sourceY = sheetTileY * m_tileHeight;

                    int drawX = x * m_tileWidth;
                    int drawY = y * m_tileHeight;

                    for (int ty = 0; ty < m_tileHeight; ty++)
                    {
                        for (int tx = 0; tx < m_tileWidth; tx++)
                        {
                            Color fetchedColor = cachedSheet.GetPixel(sourceX + tx, sourceY + ty);
                            if (fetchedColor.a == 0) continue;

                            Pixel(drawX + tx - camX, drawY + ty - camY, fetchedColor);
                        }
                    }
                }
            }
        }
    }

    // Check if world position (pixel coords) hits a solid tile
    bool IsSolidAt(int worldX, int worldY) const
    {
        if (!m_isLoaded || worldX < 0 || worldY < 0) return true;

        int tileX = worldX / m_tileWidth;
        int tileY = worldY / m_tileHeight;

        if (tileX >= m_width || tileY >= m_height) return true;

        int index = tileX + (tileY * m_width);

        for (const auto& layer : m_layers)
        {
            if (index < (int)layer.tiles.size() && layer.tiles[index].isSolid)
            {
                return true;
            }
        }

        return false;
    }

    bool IsLoaded() const { return m_isLoaded; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
};