import os
import faiss
import numpy as np
import streamlit as st
from google import genai
from google.genai import types
from pypdf import PdfReader
from sentence_transformers import SentenceTransformer

# --- Page Configuration ---
st.set_page_config(
    page_title="StudyRAG — Python + FAISS + Gemini",
    page_icon="📚",
    layout="wide",
)

# --- Sample Study Materials ---
SAMPLE_NOTES = {
    "Biology: Photosynthesis": """Photosynthesis is the process used by plants, algae, and certain bacteria to convert light energy into chemical energy. This chemical energy is stored in carbohydrate molecules, such as sugars and starches, which are synthesized from carbon dioxide and water. In most cases, oxygen is also released as a waste product.

The process occurs primarily in the chloroplasts of plant cells, which contain the green pigment chlorophyll. Photosynthesis consists of two main stages: the light-dependent reactions and the Calvin cycle (light-independent reactions).

During the light-dependent reactions, which take place in the thylakoid membrane, chlorophyll absorbs light energy and converts it into chemical energy in the form of ATP and NADPH. Water molecules are split, releasing oxygen.

The Calvin cycle takes place in the stroma of the chloroplast. It uses the ATP and NADPH produced during the light-dependent reactions to fix carbon dioxide into organic glucose molecules.""",
    "Computer Science: Operating Systems": """An operating system (OS) is system software that manages computer hardware and software resources and provides common services for computer programs. Time-sharing operating systems schedule tasks for efficient use of the system and may also include accounting software for cost allocation of processor time, mass storage, printing, and other resources.

Virtual memory is a memory management technique that provides an idealized abstraction of the storage resources that are actually available on a given machine, which creates the illusion to users of a very large main memory. Paging allows the physical address space of a process to be non-contiguous.

Deadlock occurs in concurrent computing when two or more processes are each waiting for the other to release a resource, or more than two processes are waiting for resources in a circular chain. The four Coffman conditions required for deadlock are mutual exclusion, hold and wait, no preemption, and circular wait.""",
}


# --- Cached Embedding Model ---
@st.cache_resource
def load_embedder(model_name: str = "all-MiniLM-L6-v2") -> SentenceTransformer:
    return SentenceTransformer(model_name)


# --- Core Python RAG Engine ---
class PythonStudyRAG:
    def __init__(self, embedder: SentenceTransformer):
        self.embedder = embedder
        self.chunks: list[str] = []
        self.index: faiss.IndexFlatIP | None = None

    def chunk_text(self, text: str, chunk_size: int, overlap: int) -> list[str]:
        """Splits text into overlapping character chunks."""
        chunks = []
        start = 0
        text = text.strip()
        step = max(1, chunk_size - overlap)
        while start < len(text):
            end = start + chunk_size
            chunk = text[start:end].strip()
            if chunk:
                chunks.append(chunk)
            start += step
        return chunks

    def ingest(self, text: str, chunk_size: int = 300, overlap: int = 50):
        """Chunks study material, creates embeddings, and builds a FAISS index."""
        self.chunks = self.chunk_text(text, chunk_size, overlap)
        if not self.chunks:
            self.index = None
            return

        embeddings = self.embedder.encode(self.chunks, convert_to_numpy=True)
        embeddings = np.array(embeddings, dtype="float32")
        faiss.normalize_L2(embeddings)

        dimension = embeddings.shape[1]
        self.index = faiss.IndexFlatIP(dimension)
        self.index.add(embeddings)

    def retrieve(self, query: str, top_k: int = 2) -> list[dict]:
        """Retrieves the top_k most similar chunks and their cosine similarity scores."""
        if not self.index or not self.chunks:
            return []

        query_vec = self.embedder.encode([query], convert_to_numpy=True)
        query_vec = np.array(query_vec, dtype="float32")
        faiss.normalize_L2(query_vec)

        k = min(top_k, len(self.chunks))
        scores, indices = self.index.search(query_vec, k)

        results = []
        for score, idx in zip(scores[0], indices[0]):
            if idx != -1:
                results.append(
                    {
                        "chunk_id": int(idx) + 1,
                        "score": float(score),
                        "text": self.chunks[idx],
                    }
                )
        return results

    def build_prompt(self, question: str, retrieved_chunks: list[dict]) -> str:
        context = "\n---\n".join(
            [f"[Chunk #{c['chunk_id']}]\n{c['text']}" for c in retrieved_chunks]
        )
        return f"""Use ONLY the following study material context to answer the student's question.
If the answer cannot be found in the context, state clearly that the study material does not cover it. Do not use outside knowledge.

Context:
{context}

Question: {question}
Answer:"""

    def generate_answer(self, prompt: str, api_key: str) -> str:
        client = genai.Client(api_key=api_key)
        response = client.models.generate_content(
            model="gemini-2.5-flash",
            contents=prompt,
            config=types.GenerateContentConfig(
                temperature=0.2,
            ),
        )
        return response.text


# --- Helper for File Uploads ---
def extract_text_from_upload(uploaded_file) -> str:
    if uploaded_file.name.lower().endswith(".pdf"):
        reader = PdfReader(uploaded_file)
        return "\n\n".join(page.extract_text() or "" for page in reader.pages)
    return uploaded_file.read().decode("utf-8", errors="ignore")


# --- Initialize Session State ---
embedder = load_embedder()
if "rag" not in st.session_state:
    st.session_state.rag = PythonStudyRAG(embedder)
    st.session_state.study_text = SAMPLE_NOTES["Biology: Photosynthesis"]
    st.session_state.rag.ingest(st.session_state.study_text, chunk_size=300, overlap=50)
    st.session_state.last_results = None


# --- Sidebar: Configuration & Parameters ---
with st.sidebar:
    st.header("⚙️ RAG Pipeline Settings")

    api_key = st.text_input(
        "Gemini API Key",
        value=os.environ.get("GEMINI_API_KEY", ""),
        type="password",
        help="Required for generating answers with gemini-2.5-flash.",
    )

    st.divider()
    st.subheader("Chunking & Retrieval")
    chunk_size = st.slider("Chunk Size (characters)", min_value=100, max_value=1000, value=300, step=50)
    overlap = st.slider("Chunk Overlap (characters)", min_value=0, max_value=250, value=50, step=10)
    top_k = st.slider("Top-K Chunks to Retrieve", min_value=1, max_value=5, value=2)

    st.divider()
    st.caption("Stack: Python • SentenceTransformers (`all-MiniLM-L6-v2`) • FAISS • Gemini 2.5 Flash")


# --- Main UI Layout ---
st.title("📚 StudyRAG: Grounded Study Assistant")
st.markdown("Ingest study notes or PDFs into a **FAISS vector index**, inspect retrieved chunks, and generate grounded answers with **Gemini**.")

col_left, col_right = st.columns([1, 1], gap="large")

# === LEFT COLUMN: Knowledge Base Ingestion ===
with col_left:
    st.subheader("1. Study Material & Vector Indexing")

    preset = st.selectbox("Load Sample Study Notes:", list(SAMPLE_NOTES.keys()))
    if st.button("Load Selected Sample"):
        st.session_state.study_text = SAMPLE_NOTES[preset]
        st.session_state.rag.ingest(st.session_state.study_text, chunk_size, overlap)
        st.session_state.last_results = None
        st.rerun()

    uploaded_file = st.file_uploader("Or upload a study file (.txt, .md, .pdf)", type=["txt", "md", "pdf"])
    if uploaded_file is not None:
        extracted = extract_text_from_upload(uploaded_file)
        if extracted.strip():
            st.session_state.study_text = extracted
            st.session_state.rag.ingest(st.session_state.study_text, chunk_size, overlap)
            st.session_state.last_results = None
            st.success(f"Loaded '{uploaded_file.name}' ({len(extracted)} characters).")

    edited_text = st.text_area(
        "Active Study Material (editable):",
        value=st.session_state.study_text,
        height=240,
    )

    if st.button("🔄 Re-Chunk & Rebuild FAISS Index", type="primary", use_container_width=True):
        st.session_state.study_text = edited_text
        st.session_state.rag.ingest(edited_text, chunk_size, overlap)
        st.session_state.last_results = None
        st.success(f"Indexed {len(st.session_state.rag.chunks)} chunks into FAISS!")

    # Display Indexed Chunks
    chunks = st.session_state.rag.chunks
    st.markdown(f"**Indexed Vector Chunks ({len(chunks)} total):**")
    with st.container(height=260):
        for i, chunk in enumerate(chunks, start=1):
            st.markdown(f"**Chunk #{i}** (`{len(chunk)} chars`)")
            st.caption(chunk)
            st.divider()


# === RIGHT COLUMN: Query, Retrieval Inspector & Generation ===
with col_right:
    st.subheader("2. Ask a Question & Inspect Retrieval")

    question = st.text_input(
        "Enter your question:",
        placeholder="e.g., Where does the Calvin cycle occur and what does it use?",
    )

    if st.button("🔍 Retrieve & Generate Answer", type="primary", use_container_width=True):
        if not question.strip():
            st.warning("Please enter a question first.")
        elif not st.session_state.rag.chunks:
            st.warning("Please ingest some study material first.")
        else:
            retrieved = st.session_state.rag.retrieve(question, top_k=top_k)
            prompt = st.session_state.rag.build_prompt(question, retrieved)

            answer = None
            error_msg = None
            if not api_key:
                error_msg = "No Gemini API key provided in the sidebar. Showing retrieved chunks and prompt below."
            else:
                try:
                    with st.spinner("Generating grounded answer via Gemini..."):
                        answer = st.session_state.rag.generate_answer(prompt, api_key)
                except Exception as e:
                    error_msg = f"Gemini API Error: {e}"

            st.session_state.last_results = {
                "question": question,
                "retrieved": retrieved,
                "prompt": prompt,
                "answer": answer,
                "error": error_msg,
            }

    # Display Results
    results = st.session_state.last_results
    if results:
        if results["error"]:
            st.error(results["error"])

        if results["answer"]:
            st.markdown("### ✨ Grounded Answer")
            st.info(results["answer"])

        st.markdown(f"### 🎯 Retrieved Top-{len(results['retrieved'])} Chunks (Cosine Similarity)")
        for item in results["retrieved"]:
            with st.container(border=True):
                st.markdown(f"**Chunk #{item['chunk_id']}** — Similarity Score: `{item['score']:.4f}`")
                st.write(item["text"])

        with st.expander("🛠️ Inspect Full Augmented Prompt Sent to Gemini"):
            st.code(results["prompt"], language="text")