// TODO: Imply interfaces declared in the Recorder.hpp.

#include "Recorder.hpp"
#include <iostream>

Recorder::~Recorder() {
    // 对于 lines_ 里面保存的指针指向内存要销毁掉
    for (auto [line, stmt] : lines_) {
        delete stmt;
    }
}

void Recorder::add(int line, Statement* stmt) {
    if (hasLine(line)) {
        delete lines_.at(line);
        lines_.at(line) = stmt;
    } else lines_.insert({line, stmt});
}

void Recorder::remove(int line) {
    if (hasLine(line)) {
        delete lines_.at(line);
        lines_.erase(line);
    }
}

const Statement* Recorder::get(int line) const noexcept {
    if (hasLine(line)) {
        return lines_.at(line);
    } else return nullptr;
}

bool Recorder::hasLine(int line) const noexcept {
    return (lines_.find(line) != lines_.end());
}

void Recorder::clear() noexcept {
    for (auto [line, stmt] : lines_) {
        delete stmt;
    }
    lines_.clear();
}

void Recorder::printLines() const {
    for (auto [line, stmt] : lines_) {
        std::cout << stmt->text() << std::endl; 
    }
}

int Recorder::nextLine(int line) const noexcept {
    auto it = lines_.find(line);
    if (it == lines_.end() || std::next(it) == lines_.end()) return -1;
    else return std::next(it)->first;
}

int Recorder::startLine() const {
    auto it = lines_.begin();
    if (it != lines_.end()) return it->first;
    else return -1;
}