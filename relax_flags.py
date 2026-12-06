Import("env")  # type: ignore # noqa F821


def relax_flags(env, node):
    path = str(node)
    bad_flags = ()
    no_flags_cxx = []
    no_flags_cc = []

    if "/framework" in path:
        bad_flags += (
            "missing-declarations",
            "-Wshadow",
            "-Wundef",
            "-Wdouble-promotion",
            "-Wformat-nonliteral",
            "-Wformat=2",
        )
    if "unity" in path or "/test/" in path:
        bad_flags += ("missing-declarations", "-Wundef")
    if ".pio/libdeps/" in path or "/framework" in path:
        bad_flags += (
            "missing-declarations",
            "-Wundef",
            "-Wnon-virtual-dtor",
        )
        no_flags_cxx += ["-Wno-overloaded-virtual", "-Wno-unused"]

    if not bad_flags:
        return node

    return env.Object(
        node,
        CCFLAGS=[
            f
            for f in env["CCFLAGS"]
            if not any(b in str(f) for b in bad_flags)
        ]
        + no_flags_cc,
        CXXFLAGS=[
            f
            for f in env["CXXFLAGS"]
            if not any(b in str(f) for b in bad_flags)
        ]
        + no_flags_cxx,
    )


env.AddBuildMiddleware(relax_flags, "*")  # type: ignore # noqa F821
