#pragma once
#include "HashTypes.h"

using Participant = Digest(*)(const Bytes&);

//-------------------- Windows CNG --------------------
Digest md5_reference(const Bytes& data);
Digest sha256_reference(const Bytes& data);

//-------------------- IzavovTeam --------------------
// Участник добавляет объявление своей функции.

// Jensen Lookup / Андреев
// Digest jensen_by_Andreev(const Bytes& data);
