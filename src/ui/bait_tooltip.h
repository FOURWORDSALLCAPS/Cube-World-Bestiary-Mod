#pragma once

// Install once from Initialize. Do not rewrite Speech::item_identifier_map:
// those values are dictionary keys; changing them blanks bait labels.
void InstallBaitNameHook();
