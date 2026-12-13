#include "map.h"
#include <fstream>
#include <sstream>
#include <algorithm>

bool LoadMap(const std::string& path, MapData& out) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    out = MapData();
    out.name = path;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream ss(line);
        std::string cmd;
        ss >> cmd;

        if (cmd == "length") {
            ss >> out.length;
        } else if (cmd == "color_ground" || cmd == "color_lines" || cmd == "color_environment1" || cmd == "color_environment2" || cmd == "color_sky" || cmd == "color_ring") {
            int r, g, b;
            ss >> r >> g >> b;
            if (!ss.fail()) {
                Color c = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 255 };
                
                if (cmd == "color_ground")            out.ground = c;
                else if (cmd == "color_lines")        out.lines = c;
                else if (cmd == "color_sky")          out.sky = c;
                else if (cmd == "color_environment1") out.environment1 = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 248 };
                else if (cmd == "color_environment2") out.environment2 = c;
                else if (cmd == "color_ring") out.ring = { (unsigned char)r, (unsigned char)g, (unsigned char)b, 150 };;
            }
        } else if (cmd == "ring" || cmd == "wall" || cmd == "model") {
            MapObject o;
            if (cmd == "wall")      o.type=WALL;
            else if (cmd == "ring") o.type=RING;
            else if (cmd == "model") o.type=MODEL;
            // o.type = (cmd == "ring") ? RING : WALL;
            o.used = false;
            ss >> o.x >> o.y >> o.z >> o.w >> o.h >> o.d >> o.model;
            if (!ss.fail()) {
                out.objects.push_back(o);
            }
        }
    }

    std::sort(out.objects.begin(), out.objects.end(),
              [](const MapObject& a, const MapObject& b) { return a.z < b.z; });
    return true;
}
