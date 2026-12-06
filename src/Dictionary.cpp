//
// Created by URANIUM on 06/12/2026.
//

#pragma once
#include "../include/Dictionary.h"
#include "../include/Word.h"
#include <fstream>

#include "../include/fixr.h"

namespace fixr {
    std::vector<Word> Dictionary::load_words() {
        std::ifstream data_source(DATA_SOURCE);
    }
} // fixr