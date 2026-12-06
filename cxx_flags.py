Import("env")  # type: ignore # noqa F821

# Compiler flags only for CXX
env.Append(  # type: ignore # noqa F821
    CXXFLAGS=[
        "-Wno-dangling-reference",
        "-Wnon-virtual-dtor",
        "-Woverloaded-virtual=2",
        "-Werror=overloaded-virtual",
    ]
)
