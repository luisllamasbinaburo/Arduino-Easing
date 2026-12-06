// Generate plots by sampling the production Easing implementation with a fake clock.
#include "EasingLib.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

const char* names[] = {"LINEAR", "EASE_IN_QUAD", "EASE_OUT_QUAD", "EASE_IN_OUT_QUAD",
    "EASE_IN_CUBIC", "EASE_OUT_CUBIC", "EASE_IN_OUT_CUBIC", "EASE_IN_QUART",
    "EASE_OUT_QUART", "EASE_IN_OUT_QUART", "EASE_IN_QUINT", "EASE_OUT_QUINT", "EASE_IN_OUT_QUINT"};
const char* colors[] = {"#94a3b8", "#38bdf8", "#a78bfa", "#fbbf24", "#34d399"};

std::ofstream output(const std::string& directory, const char* filename) {
    std::ofstream file((directory + '/' + filename).c_str());
    if (!file) throw std::runtime_error("Output directory must already exist and be writable");
    file << std::fixed << std::setprecision(3);
    return file;
}
void begin(std::ostream& out, int width, int height, const char* title, const char* subtitle) {
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width << "\" height=\"" << height
        << "\" viewBox=\"0 0 " << width << ' ' << height << "\" role=\"img\"><title>" << title << "</title>"
        << "<desc>" << subtitle << "</desc><rect width=\"100%\" height=\"100%\" rx=\"18\" fill=\"#0f172a\"/>"
        << "<g font-family=\"Arial,sans-serif\" fill=\"#e2e8f0\"><text x=\"30\" y=\"40\" font-size=\"26\" font-weight=\"bold\">"
        << title << "</text><text x=\"30\" y=\"69\" font-size=\"14\">" << subtitle << "</text>";
}
void axes(std::ostream& out, double x, double y, double width, double height) {
    for (int i = 0; i <= 4; ++i) {
        out << "<path d=\"M" << x << ',' << y + height * i / 4 << " h" << width << "\" stroke=\"#334155\"/>";
    }
    out << "<path d=\"M" << x << ',' << y << " v" << height << " h" << width << "\" stroke=\"#64748b\" fill=\"none\"/>";
}
void curve(std::ostream& out, const std::vector<float>& values, double x, double y,
           double width, double height, double maximum, const char* color) {
    out << "<path d=\"";
    for (unsigned i = 0; i < values.size(); ++i)
        out << (i ? " L" : "M") << x + width * i / (values.size() - 1)
            << ',' << y + height - values[i] * height / maximum;
    out << "\" stroke=\"" << color << "\" stroke-width=\"2.5\" fill=\"none\"/>";
}

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: easing_simulator <existing-output-directory>\n"; return 1; }
    try {
        const std::string directory = argv[1];
        std::vector<float> samples[13];
        for (int mode = 0; mode < 13; ++mode) {
            setSimulatedMicros(0);
            Easing easing(static_cast<ease_mode>(mode), 1000);
            easing.SetSetpoint(1);
            for (unsigned long i = 0; i <= 100; ++i) {
                setSimulatedMicros(i * 10000UL);
                samples[mode].push_back(easing.GetValue());
            }
        }
        std::ofstream csv = output(directory, "modes.csv");
        csv << std::setprecision(6) << "time_seconds";
        for (int mode = 0; mode < 13; ++mode) csv << ',' << names[mode];
        csv << '\n';
        for (unsigned i = 0; i <= 100; ++i) {
            csv << i / 100.0;
            for (int mode = 0; mode < 13; ++mode) csv << ',' << samples[mode][i];
            csv << '\n';
        }

        std::ofstream gallery = output(directory, "all-modes.svg");
        begin(gallery, 1000, 980, "13 easing curves, sampled from the library", "Normalized output from 0 to 1 over one second; each curve uses Easing::GetValue().");
        for (int mode = 0; mode < 13; ++mode) {
            const int column = mode % 3, row = mode / 3;
            const double x = 35 + 330 * column, y = 120 + 170 * row;
            gallery << "<text x=\"" << x << "\" y=\"" << y - 15 << "\" font-size=\"13\" font-weight=\"bold\">" << names[mode] << "</text>";
            axes(gallery, x, y, 270, 110);
            curve(gallery, samples[mode], x, y, 270, 110, 1, colors[(mode + 2) % 5]);
            gallery << "<text x=\"" << x << "\" y=\"" << y + 130 << "\" font-size=\"11\">0 s</text>"
                << "<text x=\"" << x + 250 << "\" y=\"" << y + 130 << "\" font-size=\"11\">1 s</text>";
        }
        gallery << "</g></svg>\n";

        std::ofstream orders = output(directory, "easing-orders.svg");
        begin(orders, 1000, 460, "Choose how a transition starts and stops", "Linear and four IN-OUT curves; increasing the order flattens the ends and steepens the middle.");
        axes(orders, 65, 110, 860, 255);
        const int selected[] = {0, 3, 6, 9, 12};
        const char* labels[] = {"Linear", "Quadratic", "Cubic (default)", "Quartic", "Quintic"};
        for (int i = 0; i < 5; ++i) {
            curve(orders, samples[selected[i]], 65, 110, 860, 255, 1, colors[i]);
            orders << "<text x=\"" << 45 + i * 190 << "\" y=\"425\" font-size=\"14\" fill=\"" << colors[i] << "\">" << labels[i] << "</text>";
        }
        orders << "<text x=\"40\" y=\"115\" font-size=\"12\">1</text><text x=\"40\" y=\"368\" font-size=\"12\">0</text>"
            << "<text x=\"65\" y=\"390\" font-size=\"12\">0 seconds</text><text x=\"865\" y=\"390\" font-size=\"12\">1 second</text></g></svg>\n";

        std::vector<float> target, actual;
        std::ofstream timeline = output(directory, "retargeting.csv");
        timeline << "time_seconds,target,value\n" << std::setprecision(6);
        setSimulatedMicros(0);
        Easing easing(EASE_IN_OUT_CUBIC, 1000);
        for (unsigned long i = 0; i <= 250; ++i) {
            setSimulatedMicros(i * 10000UL);
            const float destination = i < 60 ? 100.0f : i < 150 ? 20.0f : 80.0f;
            easing.SetSetpoint(destination);
            target.push_back(destination);
            actual.push_back(easing.GetValue());
            timeline << i / 100.0 << ',' << destination << ',' << actual.back() << '\n';
        }
        std::ofstream retarget = output(directory, "retargeting.svg");
        begin(retarget, 1000, 460, "Change the destination while moving", "Cubic IN-OUT, 1000 ms per transition; target changes at 0.6 s and 1.5 s.");
        axes(retarget, 65, 110, 860, 255);
        curve(retarget, target, 65, 110, 860, 255, 100, colors[0]);
        curve(retarget, actual, 65, 110, 860, 255, 100, colors[1]);
        retarget << "<text x=\"29\" y=\"115\" font-size=\"12\">100</text><text x=\"42\" y=\"368\" font-size=\"12\">0</text>"
            << "<text x=\"65\" y=\"390\" font-size=\"12\">0 seconds</text><text x=\"865\" y=\"390\" font-size=\"12\">2.5 seconds</text>"
            << "<text x=\"80\" y=\"425\" font-size=\"15\" fill=\"#94a3b8\">Target</text><text x=\"260\" y=\"425\" font-size=\"15\" fill=\"#38bdf8\">Interpolated value</text></g></svg>\n";

        std::ofstream banner = output(directory, "banner.svg");
        begin(banner, 1000, 200, "Arduino Easing", "Smooth numeric transitions without blocking your loop.");
        banner << "<text x=\"30\" y=\"115\" font-size=\"19\" fill=\"#38bdf8\">13 curves / float values / microsecond clock / constant memory</text>"
            << "<path d=\"M30,165 C180,165 190,140 300,140 S420,165 560,165 S680,140 800,140 S900,165 960,165\" stroke=\"#34d399\" stroke-width=\"4\" fill=\"none\"/></g></svg>\n";
        std::cout << "Generated four SVGs and two CSVs using the production easing code.\n";
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
