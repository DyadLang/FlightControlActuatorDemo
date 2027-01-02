# `GROUP` selects "Generated", "Link", "Sag", "Corners", "Data", "Switching", "Parts" or "Code".
# `All` runs every group. The groups are independent, so they can run at the same time.
const GROUP = get(ENV, "GROUP", "All")

for (group, file) in (
        ("Generated", "test_generated.jl"),
        ("Link", "test_link.jl"),
        ("Sag", "test_sag.jl"),
        ("Corners", "test_corners.jl"),
        ("Data", "test_data.jl"),
        ("Switching", "test_switching.jl"),
        ("Parts", "test_parts.jl"),
        ("Code", "test_generated_code.jl"),
    )
    GROUP in ("All", group) && include(file)
end
