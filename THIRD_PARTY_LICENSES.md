# Third-party licences and credits

**Ankits VST1** is licensed under the GNU Affero General Public License, version 3 (see [`LICENSE`](LICENSE)).
It is built on the following work, which keeps its own licence.

## JUCE

[JUCE](https://juce.com) is the framework this plugin is built on. It is available under the AGPLv3 or under a
commercial JUCE licence. This project uses it under the **AGPLv3**, which is why the plugin as a whole is released
under the AGPLv3 as well, with its complete source code public in this repository. JUCE's own licence terms are in
`JUCE/LICENSE.md` (after you clone with submodules) and at <https://juce.com/legal/juce-9-licence/>.

## Pamplejuce template (MIT)

The project structure, the CMake helper files and the CI workflows started from the
[Pamplejuce](https://github.com/sudara/pamplejuce) template. Its licence, which has to stay with the parts taken
from it, is:

```
MIT License

Copyright (c) 2022 Sudara Williams

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Git submodules

Each submodule carries its own licence file inside its folder:

| Submodule | Licence | File |
|---|---|---|
| `modules/melatonin_inspector` | MIT, Copyright (c) 2021 Sudara Williams | `modules/melatonin_inspector/LICENSE` |
| `modules/clap-juce-extensions` | MIT-style, Copyright 2019-2020 Paul Walker | `modules/clap-juce-extensions/LICENSE.md` |
| `cmake` (cmake-includes) | no licence file in the folder; see <https://github.com/sudara/cmake-includes> | |

## Other dependencies

The test framework (Catch2, downloaded by CMake) and the web UI's packages (React, Vite and others, installed by
npm) have their own licences. See each project, and `ui/package.json` for the list.
