/*  Copyright (c) MIPoPS. All Rights Reserved.
 *
 *  Use of this source code is governed by a BSD-3-Clause license that can
 *  be found in the LICENSE.txt file in the root of the source tree.
 */

//---------------------------------------------------------------------------
#pragma once
#include "Common/ProcessFile.h"
#include <map>
#include <ostream>
#include <string>
#include <vector>
#include <bitset>
using namespace MediaInfoNameSpace;
using namespace std;
class TimeCode;
//---------------------------------------------------------------------------

//***************************************************************************
// Enums
//***************************************************************************

enum caption_kind
{
    Caption_Scc,
    Caption_Screen,
    Caption_Srt,
    Caption_Unknown,
};

//***************************************************************************
// Class core
//***************************************************************************

class Core
{
public:
    // Output file of a report (XML, captions)
    struct OutFile
    {
        ostream* File = nullptr;
        string   Name;

        // Merge output described by the report (position in Merge_OutputFileNames), input if -1
        string   Merge_OutputFileName; // Only during command line parsing
        size_t   Merge_OutputPos = (size_t)-1;
    };

    // Constructor/Destructor
    Core();
    ~Core();

    // Input
    vector<String>  Inputs;
    map<caption_kind, vector<OutFile>> CaptionsFileNames; // We don't directly open an ostream because file name may change if cc are not same and/or 2nd field and/or no cc
    TimeCode*       OffsetTimeCode = nullptr;
    ostream*        WebvttFile = nullptr;
    vector<OutFile> XmlFiles;
    ostream*        Out = nullptr;
    ostream*        Err = nullptr;
    bitset<Option_Max> Options;

    // Process
    return_value    Process();
    float           State();

protected:
    void            PerFile_Clear();
};
