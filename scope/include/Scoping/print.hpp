#pragma once

void print();

namespace scoping {

namespace nested_scope {
void print();
};

void print();

void printMsg();
} // namespace scoping