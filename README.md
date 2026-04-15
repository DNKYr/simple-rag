# Simple RAG

A simple Retrieval-Augmented Generation (RAG) system built in C++. It indexes a collection of text documents, extracts relevant terms from user queries, retrieves matching documents, and uses an LLM to generate answers grounded in the retrieved content.

## How It Works

1. **Indexing** -- All text files in the `docs/` directory are tokenized and stored in an inverted index (multimap).
2. **Query** -- The agent extracts key terms from the user's question, looks up matching documents via the index, and sends the retrieved context along with the question to an LLM to produce a summarized answer.

## Requirements

- C++17 compiler (g++)
- libcurl
- An API key for the backing LLM (set as an environment variable)

A Nix flake is provided for easy setup:

```sh
nix develop
```

## Build & Run

```sh
make        # builds the 'p4' binary
./p4        # starts the interactive Q&A loop
```

To clean build artifacts:

```sh
make clean
```

## Project Structure

| File | Purpose |
|------|---------|
| `main.cpp` | Entry point -- builds index, starts interactive loop |
| `agent.cpp/h` | Manages prompt templates and LLM queries |
| `index.cpp/h` | Builds and queries the inverted document index |
| `multimap.cpp/h` | Underlying multimap data structure for the index |
| `tokenizer.cpp/h` | Text tokenization |
| `provided.cpp/h` | Base classes and factory functions |
| `docs/` | Directory of text documents to index |
| `terms.txt` | Prompt template for term extraction |
| `summarize.txt` | Prompt template for answer summarization |
