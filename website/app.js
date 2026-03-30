function search() {

    // if the window is ready
    if (!window.wasmReady) {
        alert("Still loading...");
        return;
    }

    // the course entered by the user
    const course = document.getElementById("courseInput").value.trim().toUpperCase();

    // creates the diagram
    const diagram = Module.ccall(
        'buildMermaid',
        'string',
        ['string'],
        [course]
    );
    console.log(diagram);
    // renders the diagram based on the markdown
    renderMermaid(diagram);
}

function renderMermaid(diagram) {
    // places the markdown into the div in index.html
    const container = document.getElementById("graphDiv");
    container.innerHTML = "";

    const div = document.createElement("div");
    div.className = "mermaid";
    div.textContent = diagram;

    container.appendChild(div);

    mermaid.init(undefined, div);
}