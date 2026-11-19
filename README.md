# DirectX-Project

All assets used are eather mine or supplied by the university


## Key binds
### Movement
Forwards - W
Backwards - S
Left - A
Right - D
Up - Spacebar
Down - L_CTRL

### MISC
WireFrame - 0


## If fails to build
### Linker error
Make sure that the Logic Core is linked to it
If it not go to DX11Framework > Add > Reference and then tick the box next to Logic Core

### Missing Header files
If it is flaging an error to a header file go to DX11Framwork > Properties
Then C/C++ > General and then in Additional Include Directories check if "$(SolutionDir)LogicCore\src\" is in there if not add the line