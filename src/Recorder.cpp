// TODO: Imply interfaces declared in the Recorder.hpp.

#include "Recorder.hpp"
#include <iostream>

void Recorder::add(int line, Statement* stmt) {
    if (hasLine(line)) {
        lines_.at(line) = stmt;
    } else lines_.insert({line, stmt});
}

void Recorder::remove(int line) {
    if (hasLine(line)) lines_.erase(line);
}

const Statement* Recorder::get(int line) const {
    if (hasLine(line)) {
        return lines_.at(line);
    } else return nullptr;
}

bool Recorder::hasLine(int line) const {
    return (lines_.find(line) != lines_.end());
}

void Recorder::clear() {
    lines_.clear();
}

void Recorder::printLines() const {
    for (auto [line, stmt] : lines_) {
        std::cout << line << " " << stmt->text() << std::endl; 
    }
}

int Recorder::nextLine(int line) const {
    auto it = lines_.find(line);
    if (it == lines_.end() || std::next(it) == lines_.end()) return -1;
    else return std::next(it)->first;
}

int Recorder::startLine() const {
    auto it = lines_.begin();
    if (it != lines_.end()) return it->first;
    else return -1;
}